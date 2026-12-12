#pragma once
// =====================================================================
//  UiFx.h  -  Kampus Agi yumusak arayuz efektleri
//  - Yuvarlak kose (Tag'e dokunmaz, boyut degisince kendini yeniler)
//  - Imlec ustune gelince yumusakca buyume (hover)
//  - Animasyonlu doluluk halkasi
//  - Nabiz atan "canli" nokta
//  - Alttan kayan bildirim (toast) + "Geri Al" baglantisi
//  Tek bir zamanlayici (15 ms) tum animasyonlari surer.
// =====================================================================

#include "UiTheme.h"

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    public ref class FxHover
    {
    public:
        Rectangle baseBounds;
        float amount;
        float target;
        int growPx;
        Dictionary<Control^, Point>^ childBase;
    };

    public ref class FxRing
    {
    public:
        double value;
        double shown;
        Color color;
        String^ caption;
        String^ center;
        bool locked;
    };

    public ref class UiFx abstract sealed
    {
    private:
        static Dictionary<Control^, int>^ radii;
        static Dictionary<Control^, FxHover^>^ hovers;
        static Dictionary<Control^, FxRing^>^ rings;
        static List<Control^>^ pulses;
        static System::Windows::Forms::Timer^ fxTimer;
        static double pulsePhase;
        static int pulseTick;

        static Panel^ toastPanel;
        static Label^ toastLabel;
        static LinkLabel^ toastAction;
        static System::Windows::Forms::Timer^ toastTimer;
        static EventHandler^ toastHandler;

        static Dictionary<Control^, int>^ Radii()
        {
            if (radii == nullptr) radii = gcnew Dictionary<Control^, int>();
            return radii;
        }
        static Dictionary<Control^, FxHover^>^ Hovers()
        {
            if (hovers == nullptr) hovers = gcnew Dictionary<Control^, FxHover^>();
            return hovers;
        }
        static Dictionary<Control^, FxRing^>^ Rings()
        {
            if (rings == nullptr) rings = gcnew Dictionary<Control^, FxRing^>();
            return rings;
        }
        static List<Control^>^ Pulses()
        {
            if (pulses == nullptr) pulses = gcnew List<Control^>();
            return pulses;
        }

        static void EnsureTimer()
        {
            if (fxTimer != nullptr) return;
            fxTimer = gcnew System::Windows::Forms::Timer();
            fxTimer->Interval = 15;
            fxTimer->Tick += gcnew EventHandler(&UiFx::OnFxTick);
            fxTimer->Start();
        }

    public:
        // ------------------------------------------------------------
        //  Renk yardimcisi: a'dan b'ye t oraninda karisim
        // ------------------------------------------------------------
        static Color Mix(Color a, Color b, float t)
        {
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            return Color::FromArgb((int)(a.R + (b.R - a.R) * t), (int)(a.G + (b.G - a.G) * t), (int)(a.B + (b.B - a.B) * t));
        }

        static void SetDoubleBuffered(Control^ c)
        {
            if (c == nullptr) return;
            System::Reflection::PropertyInfo^ pi = Control::typeid->GetProperty(L"DoubleBuffered",
                System::Reflection::BindingFlags::NonPublic | System::Reflection::BindingFlags::Instance);
            if (pi != nullptr) pi->SetValue(c, true, nullptr);
        }

        // ------------------------------------------------------------
        //  Yuvarlak kose
        // ------------------------------------------------------------
        static GraphicsPath^ RoundPath(RectangleF r, float radius)
        {
            GraphicsPath^ p = gcnew GraphicsPath();
            float d = radius * 2.0f;
            if (d <= 0.0f)
            {
                p->AddRectangle(r);
                return p;
            }
            if (d > r.Width) d = r.Width;
            if (d > r.Height) d = r.Height;
            p->AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
            p->AddArc(r.Right - d, r.Y, d, d, 270.0f, 90.0f);
            p->AddArc(r.Right - d, r.Bottom - d, d, d, 0.0f, 90.0f);
            p->AddArc(r.X, r.Bottom - d, d, d, 90.0f, 90.0f);
            p->CloseFigure();
            return p;
        }

        static void Round(Control^ c, int radius)
        {
            if (c == nullptr) return;
            Dictionary<Control^, int>^ map = Radii();
            if (!map->ContainsKey(c))
                c->SizeChanged += gcnew EventHandler(&UiFx::OnRoundSizeChanged);
            map[c] = radius;
            ApplyRound(c);
        }

        static void Circle(Control^ c)
        {
            Round(c, -1);
        }

        static bool HasRadius(Control^ c)
        {
            return c != nullptr && radii != nullptr && radii->ContainsKey(c);
        }

        static int RadiusOf(Control^ c)
        {
            int r = 0;
            if (c != nullptr && radii != nullptr) radii->TryGetValue(c, r);
            return r;
        }

        // Yuvarlak bolgeyi kaldir (kendisi puruzsuz cizilen kontroller icin)
        static void Unround(Control^ c)
        {
            if (c == nullptr) return;
            if (radii != nullptr) radii->Remove(c);
            System::Drawing::Region^ old = c->Region;
            c->Region = nullptr;
            if (old != nullptr) delete old;
        }

        static void OnRoundSizeChanged(Object^ sender, EventArgs^ e)
        {
            Control^ c = dynamic_cast<Control^>(sender);
            if (c != nullptr) ApplyRound(c);
        }

        static void ApplyRound(Control^ c)
        {
            int r = 0;
            if (!Radii()->TryGetValue(c, r)) return;
            if (c->Width <= 2 || c->Height <= 2) return;
            float rad = (r < 0) ? Math::Min(c->Width, c->Height) / 2.0f : (float)r;
            GraphicsPath^ p = RoundPath(RectangleF(0.0f, 0.0f, (float)c->Width, (float)c->Height), rad);
            System::Drawing::Region^ old = c->Region;
            c->Region = gcnew System::Drawing::Region(p);
            delete p;
            if (old != nullptr) delete old;
        }

        // ------------------------------------------------------------
        //  Imlec ustune gelince yumusak buyume
        //  growPx: her kenardan kac piksel buyuyecegi
        // ------------------------------------------------------------
        static void EnableHover(Control^ c, int growPx)
        {
            if (c == nullptr || Hovers()->ContainsKey(c)) return;
            FxHover^ h = gcnew FxHover();
            h->baseBounds = c->Bounds;
            h->amount = 0.0f;
            h->target = 0.0f;
            h->growPx = growPx;
            h->childBase = gcnew Dictionary<Control^, Point>();
            Hovers()->Add(c, h);
            EnsureTimer();
        }

        static void StepHover(Control^ c, FxHover^ h, Point mouse, Form^ active)
        {
            bool over = false;
            if (c->Visible && c->Parent != nullptr && c->IsHandleCreated && active != nullptr && c->FindForm() == active)
            {
                Rectangle scr = c->Parent->RectangleToScreen(h->baseBounds);
                over = scr.Contains(mouse);
            }
            h->target = over ? 1.0f : 0.0f;

            if (h->amount == h->target)
            {
                // Dinlenirken: pencere boyutu ya da duzen degistiyse yeni yeri ogren
                if (h->amount == 0.0f && !c->Bounds.Equals(h->baseBounds))
                    h->baseBounds = c->Bounds;
                return;
            }

            Dictionary<Control^, Point>^ kids = h->childBase;
            if (h->amount == 0.0f)
            {
                kids->Clear();
                for each (Control^ ch in c->Controls)
                    if (ch->Dock == DockStyle::None) kids[ch] = ch->Location;
            }

            float next = h->amount + (h->target - h->amount) * 0.30f;
            if (Math::Abs(h->target - next) < 0.05f) next = h->target;
            h->amount = next;

            int g = (int)Math::Round((double)(h->growPx * h->amount));
            Rectangle b = h->baseBounds;
            c->Bounds = Rectangle(b.X - g, b.Y - g, b.Width + 2 * g, b.Height + 2 * g);
            for each (KeyValuePair<Control^, Point> kv in kids)
                kv.Key->Location = Point(kv.Value.X + g, kv.Value.Y + g);
        }

        // ------------------------------------------------------------
        //  Nabiz atan nokta
        // ------------------------------------------------------------
        static void AddPulse(Control^ c)
        {
            if (c == nullptr || Pulses()->Contains(c)) return;
            Pulses()->Add(c);
            SetDoubleBuffered(c);
            EnsureTimer();
        }

        static double PulsePhase() { return pulsePhase; }

        // ------------------------------------------------------------
        //  Doluluk halkasi (donut)
        // ------------------------------------------------------------
        static void MakeRing(Control^ host, Color color, String^ caption)
        {
            if (host == nullptr || Rings()->ContainsKey(host)) return;
            FxRing^ r = gcnew FxRing();
            r->value = 0.0;
            r->shown = 0.0;
            r->color = color;
            r->caption = caption;
            r->center = nullptr;
            r->locked = false;
            Rings()->Add(host, r);
            SetDoubleBuffered(host);
            host->Paint += gcnew PaintEventHandler(&UiFx::PaintRing);
            EnsureTimer();
        }

        static void SetRing(Control^ host, double value, Color color, String^ caption, String^ center, bool locked)
        {
            FxRing^ r = nullptr;
            if (host == nullptr || !Rings()->TryGetValue(host, r)) return;
            if (value < 0.0) value = 0.0;
            if (value > 100.0) value = 100.0;
            r->value = value;
            r->color = color;
            r->caption = caption;
            r->center = center;
            r->locked = locked;
            host->Invalidate();
        }

        static void PaintRing(Object^ sender, PaintEventArgs^ e)
        {
            Control^ host = safe_cast<Control^>(sender);
            FxRing^ r = nullptr;
            if (!Rings()->TryGetValue(host, r)) return;

            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;

            float size = (float)Math::Min(host->Width, host->Height) - 4.0f;
            float thick = Math::Max(5.0f, size * 0.11f);
            RectangleF box = RectangleF((host->Width - size) / 2.0f + thick / 2.0f,
                (host->Height - size) / 2.0f + thick / 2.0f, size - thick, size - thick);

            Pen^ track = gcnew Pen(UiTheme::Argb(236, 233, 246), thick);
            g->DrawEllipse(track, box);
            delete track;

            if (!r->locked && r->shown > 0.5)
            {
                Pen^ arc = gcnew Pen(r->color, thick);
                arc->StartCap = LineCap::Round;
                arc->EndCap = LineCap::Round;
                g->DrawArc(arc, box, -90.0f, (float)(360.0 * r->shown / 100.0));
                delete arc;
            }

            String^ center;
            if (r->locked) center = L"\u2014";
            else if (r->center != nullptr) center = r->center;
            else center = String::Format(L"%{0:0}", r->shown);

            System::Drawing::Font^ big = gcnew System::Drawing::Font(L"Segoe UI", Math::Max(10.0f, size * 0.23f),
                FontStyle::Bold, GraphicsUnit::Pixel);
            System::Drawing::Font^ smallFont = gcnew System::Drawing::Font(L"Segoe UI", Math::Max(8.0f, size * 0.13f),
                FontStyle::Regular, GraphicsUnit::Pixel);
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;

            float cy = host->Height / 2.0f;
            float bigH = size * 0.30f;
            float capH = size * 0.18f;
            SolidBrush^ navy = gcnew SolidBrush(r->locked ? UiTheme::Argb(150, 156, 178) : UiTheme::Argb(24, 39, 71));
            SolidBrush^ gray = gcnew SolidBrush(UiTheme::Argb(110, 116, 140));
            g->DrawString(center, big, navy, RectangleF(0.0f, cy - bigH * 0.70f, (float)host->Width, bigH), sf);
            String^ cap = r->caption;
            if (r->locked) cap = L"kapal\u0131";
            if (cap != nullptr && cap->Length > 0)
                g->DrawString(cap, smallFont, gray, RectangleF(0.0f, cy + bigH * 0.28f, (float)host->Width, capH), sf);

            delete big;
            delete smallFont;
            delete sf;
            delete navy;
            delete gray;
        }

        // ------------------------------------------------------------
        //  Ortak zamanlayici
        // ------------------------------------------------------------
        static void OnFxTick(Object^ sender, EventArgs^ e)
        {
            pulsePhase += 0.09;
            if (pulsePhase > 6.283185) pulsePhase -= 6.283185;

            Point mouse = Control::MousePosition;
            Form^ active = Form::ActiveForm;

            for each (KeyValuePair<Control^, FxHover^> kv in Hovers())
                StepHover(kv.Key, kv.Value, mouse, active);

            for each (KeyValuePair<Control^, FxRing^> kv in Rings())
            {
                FxRing^ r = kv.Value;
                double diff = r->value - r->shown;
                if (Math::Abs(diff) > 0.05)
                {
                    r->shown += diff * 0.10;
                    if (Math::Abs(r->value - r->shown) < 0.25) r->shown = r->value;
                    kv.Key->Invalidate();
                }
            }

            pulseTick++;
            if (pulseTick % 4 == 0)
                for each (Control^ p in Pulses())
                    if (p->Visible) p->Invalidate();
        }

        // ------------------------------------------------------------
        //  Bildirim (toast)
        // ------------------------------------------------------------
        static void Toast(Form^ form, String^ text, String^ actionText, EventHandler^ action)
        {
            if (form == nullptr || text == nullptr) return;
            if (toastPanel == nullptr || toastPanel->IsDisposed)
            {
                toastPanel = gcnew Panel();
                toastPanel->BackColor = UiTheme::Argb(24, 39, 71);
                toastPanel->Height = 46;
                toastPanel->Visible = false;

                toastLabel = gcnew Label();
                toastLabel->ForeColor = Color::White;
                toastLabel->AutoSize = false;
                toastLabel->TextAlign = ContentAlignment::MiddleLeft;
                toastLabel->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
                toastLabel->Location = Point(18, 0);
                toastPanel->Controls->Add(toastLabel);

                toastAction = gcnew LinkLabel();
                toastAction->AutoSize = true;
                toastAction->LinkColor = UiTheme::Argb(255, 186, 160);
                toastAction->ActiveLinkColor = Color::White;
                toastAction->LinkBehavior = LinkBehavior::HoverUnderline;
                toastAction->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.5f, FontStyle::Bold);
                toastAction->LinkClicked += gcnew LinkLabelLinkClickedEventHandler(&UiFx::OnToastAction);
                toastPanel->Controls->Add(toastAction);

                toastTimer = gcnew System::Windows::Forms::Timer();
                toastTimer->Tick += gcnew EventHandler(&UiFx::OnToastTimer);
            }
            if (toastPanel->Parent != form) form->Controls->Add(toastPanel);

            toastHandler = action;
            int actionW = 0;
            if (actionText != nullptr && action != nullptr)
            {
                toastAction->Text = actionText;
                toastAction->Visible = true;
                actionW = TextRenderer::MeasureText(actionText, toastAction->Font).Width + 28;
            }
            else toastAction->Visible = false;

            System::Drawing::Size need = TextRenderer::MeasureText(text, toastLabel->Font);
            int w = Math::Min(form->ClientSize.Width - 40, need.Width + 44 + actionW);
            toastLabel->Text = text;
            toastLabel->Size = System::Drawing::Size(Math::Max(40, w - 36 - actionW), 46);
            toastAction->Location = Point(w - actionW + 8, 14);
            toastPanel->Width = w;
            toastPanel->Location = Point((form->ClientSize.Width - w) / 2, form->ClientSize.Height - 46 - 44);
            Round(toastPanel, 14);
            toastPanel->Visible = true;
            toastPanel->BringToFront();

            toastTimer->Stop();
            toastTimer->Interval = (action != nullptr) ? 5500 : 3400;
            toastTimer->Start();
        }

        static void OnToastTimer(Object^ sender, EventArgs^ e)
        {
            toastTimer->Stop();
            if (toastPanel != nullptr) toastPanel->Visible = false;
        }

        static void OnToastAction(Object^ sender, LinkLabelLinkClickedEventArgs^ e)
        {
            toastTimer->Stop();
            toastPanel->Visible = false;
            EventHandler^ h = toastHandler;
            toastHandler = nullptr;
            if (h != nullptr) h->Invoke(sender, EventArgs::Empty);
        }
    };
}
