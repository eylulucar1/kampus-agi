#pragma once
#include "CampusConfig.h"

// =====================================================================
//  CampusEditorCanvas - Kampus Kurulumu ekranindaki harita duzenleyici
//  Plan resminin ustune tiklayarak bina / giris / dolap koyulur, yollar
//  cizilir, noktalar surukle-birak ile tasinir. Kod ile olusturulur
//  (tasarimcida yerine bos bir panel durur).
// =====================================================================
namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Drawing::Text;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    public enum class EditorTool { Select = 0, Building = 1, Gate = 2, Locker = 3, Road = 4, Stairs = 5, Delete = 6, Scale = 7 };

    public ref class CampusEditorCanvas : public Panel
    {
    public:
        event EventHandler^ SelectionChanged;   // secili nokta degisti
        event EventHandler^ ConfigChanged;      // harita degisti (kaydedilmemis)
        event EventHandler^ ScaleMeasured;      // olcek icin iki nokta secildi

    private:
        CampusConfig^ cfg;
        Image^ image;
        EditorTool tool;
        CampusPoint^ selected;
        CampusPoint^ dragging;
        CampusPoint^ roadStart;
        bool moved;
        PointF mouse;
        bool hasMouse;
        bool scaleFirst;
        PointF scaleA;
        float measured;
        float viewScale;
        float offX;
        float offY;

    public:
        CampusEditorCanvas()
        {
            DoubleBuffered = true;
            ResizeRedraw = true;
            BackColor = Color::FromArgb(246, 244, 252);
            tool = EditorTool::Select;
            viewScale = 1.0f;
            measured = 0;
        }

        void SetConfig(CampusConfig^ config, Image^ mapImage)
        {
            cfg = config;
            image = mapImage;
            selected = nullptr;
            roadStart = nullptr;
            dragging = nullptr;
            scaleFirst = false;
            Invalidate();
            SelectionChanged(this, EventArgs::Empty);
        }

        void SetImage(Image^ mapImage)
        {
            image = mapImage;
            Invalidate();
        }

        void SetTool(EditorTool t)
        {
            tool = t;
            roadStart = nullptr;
            scaleFirst = false;
            Invalidate();
        }

        property CampusPoint^ Selected
        {
            CampusPoint^ get() { return selected; }
        }

        property float MeasuredUnits
        {
            float get() { return measured; }
        }

        void RefreshView() { Invalidate(); }

    private:
        float VisualUnit() { return Math::Max(0.6f, cfg->Width / 900.0f); }

        void UpdateView()
        {
            float W = cfg->Width;
            float H = cfg->Height;
            viewScale = Math::Min((Width - 30.0f) / W, (Height - 30.0f) / H);
            if (viewScale <= 0) viewScale = 0.1f;
            offX = (Width - W * viewScale) / 2.0f;
            offY = (Height - H * viewScale) / 2.0f;
        }

        PointF ToMap(Point p)
        {
            UpdateView();
            return PointF((p.X - offX) / viewScale, (p.Y - offY) / viewScale);
        }

        float Tolerance() { return 12.0f / viewScale; }

        CampusPoint^ HitPoint(PointF m)
        {
            CampusPoint^ best = nullptr;
            float bestD = Tolerance();
            for each (CampusPoint^ p in cfg->Points)
            {
                float dx = p->X - m.X;
                float dy = p->Y - m.Y;
                float d = (float)Math::Sqrt(dx * dx + dy * dy);
                if (d <= bestD) { bestD = d; best = p; }
            }
            if (best != nullptr) return best;
            if (image == nullptr)
            {
                for each (CampusPoint^ p in cfg->Points)
                    if (p->Kind == PointKind::Building && !p->Box.IsEmpty && p->Box.Contains(m)) return p;
            }
            return nullptr;
        }

        CampusRoad^ HitRoad(PointF m)
        {
            for each (CampusRoad^ r in cfg->Roads)
            {
                CampusPoint^ a = cfg->Find(r->A);
                CampusPoint^ b = cfg->Find(r->B);
                if (a == nullptr || b == nullptr) continue;
                float vx = b->X - a->X;
                float vy = b->Y - a->Y;
                float len2 = vx * vx + vy * vy;
                if (len2 <= 0) continue;
                float t = ((m.X - a->X) * vx + (m.Y - a->Y) * vy) / len2;
                t = Math::Max(0.0f, Math::Min(1.0f, t));
                float px = a->X + t * vx - m.X;
                float py = a->Y + t * vy - m.Y;
                if (Math::Sqrt(px * px + py * py) <= Tolerance() * 0.6f) return r;
            }
            return nullptr;
        }

        CampusPoint^ AddPoint(PointKind kind, PointF at)
        {
            CampusPoint^ p = gcnew CampusPoint();
            p->Kind = kind;
            p->X = at.X;
            p->Y = at.Y;
            switch (kind)
            {
            case PointKind::Building:
                p->Id = cfg->NewId(L"B");
                p->Category = BuildingKind::Faculty;
                p->Name = String::Format(L"Yeni bina {0}", cfg->CountOf(PointKind::Building) + 1);
                if (image == nullptr)
                {
                    float v = VisualUnit();
                    p->Box = RectangleF(at.X - 80.0f * v, at.Y - 90.0f * v, 160.0f * v, 80.0f * v);
                }
                break;
            case PointKind::Gate:
                p->Id = cfg->NewId(L"G");
                p->Name = String::Format(L"Giri\u015f {0}", cfg->CountOf(PointKind::Gate) + 1);
                break;
            case PointKind::Locker:
                p->Id = cfg->NewId(L"L");
                p->Name = String::Format(L"Takas dolab\u0131 {0}", cfg->CountOf(PointKind::Locker) + 1);
                break;
            default:
                p->Id = cfg->NewId(L"J");
                p->Name = L"";
                break;
            }
            cfg->Points->Add(p);
            return p;
        }

        void SetSelected(CampusPoint^ p)
        {
            selected = p;
            SelectionChanged(this, EventArgs::Empty);
        }

        void Changed()
        {
            Invalidate();
            ConfigChanged(this, EventArgs::Empty);
        }

    protected:
        virtual void OnMouseDown(MouseEventArgs^ e) override
        {
            Panel::OnMouseDown(e);
            Focus();
            if (cfg == nullptr) return;
            if (e->Button == System::Windows::Forms::MouseButtons::Right)
            {
                roadStart = nullptr;   // yol zincirini bitir
                scaleFirst = false;
                Invalidate();
                return;
            }
            PointF m = ToMap(e->Location);
            if (m.X < 0 || m.Y < 0 || m.X > cfg->Width || m.Y > cfg->Height) return;
            CampusPoint^ hit = HitPoint(m);

            switch (tool)
            {
            case EditorTool::Select:
                SetSelected(hit);
                dragging = hit;
                moved = false;
                break;
            case EditorTool::Building:
                if (hit == nullptr) { SetSelected(AddPoint(PointKind::Building, m)); Changed(); }
                else SetSelected(hit);
                break;
            case EditorTool::Gate:
                if (hit == nullptr) { SetSelected(AddPoint(PointKind::Gate, m)); Changed(); }
                else SetSelected(hit);
                break;
            case EditorTool::Locker:
                if (hit == nullptr) { SetSelected(AddPoint(PointKind::Locker, m)); Changed(); }
                else SetSelected(hit);
                break;
            case EditorTool::Road:
            case EditorTool::Stairs:
            {
                // Bos yere tiklanirsa orada bir yol noktasi (kavsak) olusur
                CampusPoint^ node = hit;
                if (node == nullptr) node = AddPoint(PointKind::Junction, m);
                if (roadStart != nullptr && roadStart != node)
                    cfg->AddRoad(roadStart->Id, node->Id, tool == EditorTool::Stairs);
                roadStart = node;   // zincir devam eder; sag tik ile biter
                Changed();
                break;
            }
            case EditorTool::Delete:
                if (hit != nullptr)
                {
                    cfg->RemovePoint(hit);
                    if (selected == hit) SetSelected(nullptr);
                    Changed();
                }
                else
                {
                    CampusRoad^ r = HitRoad(m);
                    if (r != nullptr) { cfg->Roads->Remove(r); Changed(); }
                }
                break;
            case EditorTool::Scale:
                if (!scaleFirst)
                {
                    scaleA = m;
                    scaleFirst = true;
                    Invalidate();
                }
                else
                {
                    float dx = m.X - scaleA.X;
                    float dy = m.Y - scaleA.Y;
                    measured = (float)Math::Sqrt(dx * dx + dy * dy);
                    scaleFirst = false;
                    Invalidate();
                    if (measured > 1.0f) ScaleMeasured(this, EventArgs::Empty);
                }
                break;
            default:
                break;
            }
        }

        virtual void OnMouseMove(MouseEventArgs^ e) override
        {
            Panel::OnMouseMove(e);
            if (cfg == nullptr) return;
            PointF m = ToMap(e->Location);
            if (dragging != nullptr && e->Button == System::Windows::Forms::MouseButtons::Left)
            {
                float dx = m.X - dragging->X;
                float dy = m.Y - dragging->Y;
                dragging->X = m.X;
                dragging->Y = m.Y;
                if (!dragging->Box.IsEmpty)
                    dragging->Box = RectangleF(dragging->Box.X + dx, dragging->Box.Y + dy, dragging->Box.Width, dragging->Box.Height);
                moved = true;
            }
            mouse = m;
            hasMouse = true;
            Cursor = (tool == EditorTool::Select && HitPoint(m) != nullptr) ? Cursors::SizeAll : Cursors::Cross;
            Invalidate();
        }

        virtual void OnMouseUp(MouseEventArgs^ e) override
        {
            Panel::OnMouseUp(e);
            if (dragging != nullptr && moved) Changed();
            dragging = nullptr;
        }

        virtual void OnMouseLeave(EventArgs^ e) override
        {
            Panel::OnMouseLeave(e);
            hasMouse = false;
            Invalidate();
        }

        virtual bool IsInputKey(Keys keyData) override
        {
            if (keyData == Keys::Escape || keyData == Keys::Delete) return true;
            return Panel::IsInputKey(keyData);
        }

        virtual void OnKeyDown(KeyEventArgs^ e) override
        {
            Panel::OnKeyDown(e);
            if (e->KeyCode == Keys::Escape)
            {
                roadStart = nullptr;
                scaleFirst = false;
                Invalidate();
            }
            else if (e->KeyCode == Keys::Delete && selected != nullptr && cfg != nullptr)
            {
                cfg->RemovePoint(selected);
                SetSelected(nullptr);
                Changed();
            }
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TextRenderingHint = TextRenderingHint::AntiAliasGridFit;
            g->InterpolationMode = InterpolationMode::HighQualityBicubic;
            g->Clear(BackColor);
            if (cfg == nullptr) return;

            UpdateView();
            Color navy = Color::FromArgb(24, 39, 71);
            RectangleF area = RectangleF(offX, offY, cfg->Width * viewScale, cfg->Height * viewScale);
            if (image != nullptr) g->DrawImage(image, area);
            else g->FillRectangle(gcnew SolidBrush(Color::FromArgb(188, 234, 213)), area);
            g->DrawRectangle(gcnew Pen(Color::FromArgb(200, 195, 225)), area.X, area.Y, area.Width, area.Height);

            g->TranslateTransform(offX, offY);
            g->ScaleTransform(viewScale, viewScale);
            float v = VisualUnit();
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            System::Drawing::Font^ font = gcnew System::Drawing::Font(L"Segoe UI", 9.0f * v, FontStyle::Bold);
            System::Drawing::Font^ smallFont = gcnew System::Drawing::Font(L"Segoe UI", 7.5f * v, FontStyle::Bold);

            // Yollar
            for each (CampusRoad^ r in cfg->Roads)
            {
                CampusPoint^ a = cfg->Find(r->A);
                CampusPoint^ b = cfg->Find(r->B);
                if (a == nullptr || b == nullptr) continue;
                Pen^ p;
                if (r->Stairs)
                {
                    p = gcnew Pen(Color::FromArgb(150, 120, 96), 4.0f * v);
                    p->DashPattern = gcnew cli::array<float> { 2.0f, 1.5f };
                }
                else
                {
                    p = gcnew Pen(Color::FromArgb(220, 255, 134, 94), 5.0f * v);
                    p->StartCap = LineCap::Round;
                    p->EndCap = LineCap::Round;
                }
                g->DrawLine(p, a->X, a->Y, b->X, b->Y);
            }

            // Cizilmekte olan yol / olcek cizgisi
            if (hasMouse && roadStart != nullptr)
            {
                Pen^ rubber = gcnew Pen(Color::FromArgb(160, 24, 39, 71), 2.0f * v);
                rubber->DashPattern = gcnew cli::array<float> { 3.0f, 2.0f };
                g->DrawLine(rubber, roadStart->X, roadStart->Y, mouse.X, mouse.Y);
            }
            if (scaleFirst)
            {
                Pen^ ruler = gcnew Pen(Color::FromArgb(201, 79, 42), 2.5f * v);
                PointF to = hasMouse ? mouse : scaleA;
                g->DrawLine(ruler, scaleA, to);
                g->FillEllipse(gcnew SolidBrush(Color::FromArgb(201, 79, 42)), scaleA.X - 4 * v, scaleA.Y - 4 * v, 8 * v, 8 * v);
            }

            // Noktalar
            for each (CampusPoint^ p in cfg->Points)
            {
                bool sel = p == selected;
                switch (p->Kind)
                {
                case PointKind::Building:
                {
                    Color fill = BuildingColor(p->Category);
                    if (image == nullptr && !p->Box.IsEmpty)
                    {
                        g->FillRectangle(gcnew SolidBrush(Color::FromArgb(230, fill)), p->Box);
                        g->DrawString(p->Name, font, gcnew SolidBrush(Color::White), p->Box, sf);
                    }
                    else
                    {
                        SizeF size = g->MeasureString(p->Name, smallFont);
                        RectangleF chip = RectangleF(p->X - size.Width / 2.0f - 6.0f * v, p->Y - 30.0f * v, size.Width + 12.0f * v, 19.0f * v);
                        g->FillRectangle(gcnew SolidBrush(Color::FromArgb(240, 255, 255, 255)), chip);
                        g->DrawRectangle(gcnew Pen(fill, 1.5f * v), chip.X, chip.Y, chip.Width, chip.Height);
                        g->DrawString(p->Name, smallFont, gcnew SolidBrush(navy), chip, sf);
                    }
                    // kapi (graf dugumu)
                    g->FillEllipse(gcnew SolidBrush(Color::White), p->X - 7 * v, p->Y - 7 * v, 14 * v, 14 * v);
                    g->DrawEllipse(gcnew Pen(fill, 3.0f * v), p->X - 7 * v, p->Y - 7 * v, 14 * v, 14 * v);
                    break;
                }
                case PointKind::Gate:
                {
                    SizeF size = g->MeasureString(p->Name, smallFont);
                    RectangleF chip = RectangleF(p->X - size.Width / 2.0f - 6.0f * v, p->Y - 9.5f * v, size.Width + 12.0f * v, 19.0f * v);
                    g->FillRectangle(gcnew SolidBrush(navy), chip);
                    g->DrawString(p->Name, smallFont, gcnew SolidBrush(Color::White), chip, sf);
                    break;
                }
                case PointKind::Locker:
                {
                    RectangleF box = RectangleF(p->X - 10 * v, p->Y - 10 * v, 20 * v, 20 * v);
                    g->FillRectangle(gcnew SolidBrush(Color::FromArgb(108, 92, 196)), box);
                    g->DrawString(L"D", smallFont, gcnew SolidBrush(Color::White), box, sf);
                    break;
                }
                default:
                    g->FillEllipse(gcnew SolidBrush(Color::FromArgb(255, 134, 94)), p->X - 5 * v, p->Y - 5 * v, 10 * v, 10 * v);
                    break;
                }
                if (sel || p == roadStart)
                    g->DrawEllipse(gcnew Pen(Color::FromArgb(255, 196, 0), 3.0f * v), p->X - 14 * v, p->Y - 14 * v, 28 * v, 28 * v);
            }

            g->ResetTransform();
            if (cfg->Points->Count == 0)
            {
                String^ help = L"Kamp\u00fcs\u00fcn\u00fc buraya kur:\r\n\r\n1) Soldan kamp\u00fcs plan\u0131 resmini y\u00fckle (iste\u011fe ba\u011fl\u0131)\r\n"
                    L"2) \"Bina ekle\" se\u00e7ip binalar\u0131n kap\u0131s\u0131na t\u0131kla\r\n3) \"Yol \u00e7iz\" ile kap\u0131lar\u0131 birbirine ba\u011fla\r\n"
                    L"4) Sa\u011fda her binan\u0131n masa / oda say\u0131lar\u0131n\u0131 yaz";
                g->DrawString(help, gcnew System::Drawing::Font(L"Segoe UI", 11.0f), gcnew SolidBrush(navy),
                    RectangleF(area.X + 30, area.Y + 30, area.Width - 60, area.Height - 60), sf);
            }
        }

    public:
        static Color BuildingColor(BuildingKind k)
        {
            switch (k)
            {
            case BuildingKind::Faculty: return Color::FromArgb(13, 118, 108);
            case BuildingKind::Library: return Color::FromArgb(141, 123, 229);
            case BuildingKind::Cafeteria: return Color::FromArgb(221, 176, 69);
            case BuildingKind::Sports: return Color::FromArgb(255, 138, 101);
            case BuildingKind::Parking: return Color::FromArgb(77, 175, 133);
            case BuildingKind::LockerHall: return Color::FromArgb(108, 92, 196);
            default: return Color::FromArgb(140, 146, 170);
            }
        }
    };
}
