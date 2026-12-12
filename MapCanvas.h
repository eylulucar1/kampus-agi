#pragma once
#include "CampusConfig.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace System::Windows::Forms;
using namespace System::Collections::Generic;

// =====================================================================
//  Kampus haritasi
//  Okulun kampus kurulumundan (CampusConfig) cizilir: plan resmi varsa
//  resmin ustune, yoksa sade bina kutulariyla.
//  Rota, cekirdekteki CampusGraph'in sonucudur (ShowRoute).
//  Musteri yalnizca rotayi gorur. Gelistirici modunda (DeveloperView)
//  Dijkstra / A* secimi ve algoritmanin gezdigi dugumler de gorunur.
// =====================================================================
public ref class MapCanvas : public Panel
{
public:
    // Gelistirici modundaki Dijkstra / A* dugmesine basilinca
    event EventHandler^ AlgorithmChanged;

private:
    CampusReservationNetwork::CampusConfig^ cfg;
    Image^ mapImage;
    Dictionary<String^, PointF>^ nodePts;

    // Son rota
    List<String^>^ routeIds;
    List<String^>^ visitedIds;
    String^ algoName;
    int visitedCount;
    double micros;
    float meters;

    bool devView;
    bool devAStar;

    // Animasyonlar
    int reveal;
    System::Windows::Forms::Timer^ revealTimer;
    bool walking;
    float walkDist;
    System::Windows::Forms::Timer^ walkTimer;

    RectangleF pillDijkstra;
    RectangleF pillAStar;

    // Yakinlastirma: tekerlek, +/- dugmeleri, surukleyerek kaydirma
    float zoom;
    float zoomTarget;
    PointF zoomAnchor;
    float panX;
    float panY;
    bool dragging;
    bool dragMoved;
    Point dragStart;
    PointF panStart;
    int hoverButton;          // 0 yok, 1 arti, 2 eksi, 3 sigdir
    RectangleF btnPlus;
    RectangleF btnMinus;
    RectangleF btnFit;
    System::Windows::Forms::Timer^ zoomTimer;

public:
    MapCanvas()
    {
        DoubleBuffered = true;
        ResizeRedraw = true;
        nodePts = gcnew Dictionary<String^, PointF>();
        routeIds = gcnew List<String^>();
        visitedIds = gcnew List<String^>();
        algoName = L"A*";
        visitedCount = 0;
        micros = 0;
        meters = 0;
        devView = false;
        devAStar = true;
        reveal = 0;
        revealTimer = gcnew System::Windows::Forms::Timer();
        revealTimer->Interval = 70;
        revealTimer->Tick += gcnew EventHandler(this, &MapCanvas::OnRevealTick);
        walking = false;
        walkDist = 0;
        walkTimer = gcnew System::Windows::Forms::Timer();
        walkTimer->Interval = 30;
        walkTimer->Tick += gcnew EventHandler(this, &MapCanvas::OnWalkTick);
        zoom = 1.0f;
        zoomTarget = 1.0f;
        panX = 0.0f;
        panY = 0.0f;
        dragging = false;
        dragMoved = false;
        hoverButton = 0;
        zoomTimer = gcnew System::Windows::Forms::Timer();
        zoomTimer->Interval = 15;
        zoomTimer->Tick += gcnew EventHandler(this, &MapCanvas::OnZoomTick);
        SetStyle(ControlStyles::Selectable, true);
        TabStop = true;
    }

    // Disaridan da cagrilabilir (ornegin klavye kisayolu)
    void ZoomBy(float factor)
    {
        StartZoom(zoomTarget * factor, PointF(Width / 2.0f, Height / 2.0f));
    }

    void ResetZoom()
    {
        zoom = 1.0f;
        zoomTarget = 1.0f;
        panX = 0.0f;
        panY = 0.0f;
        zoomTimer->Stop();
        Invalidate();
    }

    void SetConfig(CampusReservationNetwork::CampusConfig^ config)
    {
        cfg = config;
        nodePts->Clear();
        for each (CampusReservationNetwork::CampusPoint^ p in cfg->Points)
            nodePts[p->Id] = PointF(p->X, p->Y);
        mapImage = cfg->LoadMapImage();
        ClearRoute();
    }

    PointF NodePoint(String^ id)
    {
        PointF p;
        if (id != nullptr && nodePts->TryGetValue(id, p)) return p;
        return PointF(0, 0);
    }

    // Musteri gorunumunde hep A* (hizli); gelistirici modunda secilebilir
    property bool UseAStar
    {
        bool get() { return devView ? devAStar : true; }
    }

    property bool DeveloperView
    {
        bool get() { return devView; }
        void set(bool v) { devView = v; Invalidate(); }
    }

    void ShowRoute(List<String^>^ path, List<String^>^ visited, String^ algorithm, int visitedNodes, double elapsedMicros, float routeMeters)
    {
        routeIds = path;
        visitedIds = visited;
        algoName = algorithm;
        visitedCount = visitedNodes;
        micros = elapsedMicros;
        meters = routeMeters;
        walking = false;
        walkTimer->Stop();
        if (devView)
        {
            reveal = 0;
            revealTimer->Start();   // gezilen dugumler tek tek belirir
        }
        else reveal = visitedIds->Count;
        Invalidate();
    }

    void ClearRoute()
    {
        routeIds = gcnew List<String^>();
        visitedIds = gcnew List<String^>();
        walking = false;
        walkTimer->Stop();
        revealTimer->Stop();
        reveal = 0;
        Invalidate();
    }

    float RouteMeters() { return meters; }

    // "Yol Tarifini Baslat": nokta rota boyunca yurur
    void StartWalk()
    {
        if (RoutePoints()->Count < 2) return;
        reveal = visitedIds->Count;
        revealTimer->Stop();
        walkDist = 0;
        walking = true;
        walkTimer->Start();
    }

private:
    List<PointF>^ RoutePoints()
    {
        List<PointF>^ pts = gcnew List<PointF>();
        for each (String^ id in routeIds)
        {
            PointF p;
            if (nodePts->TryGetValue(id, p)) pts->Add(p);
        }
        return pts;
    }

    void OnRevealTick(Object^ sender, EventArgs^ e)
    {
        reveal++;
        if (reveal >= visitedIds->Count)
        {
            reveal = visitedIds->Count;
            revealTimer->Stop();
        }
        Invalidate();
    }

    void OnWalkTick(Object^ sender, EventArgs^ e)
    {
        List<PointF>^ pts = RoutePoints();
        float total = PathLength(pts);
        walkDist += 5.0f * VisualUnit();
        if (walkDist >= total)
        {
            walkDist = total;
            walkTimer->Stop();
        }
        Invalidate();
    }

    float MapWidth() { return cfg == nullptr ? 810.0f : cfg->Width; }
    float MapHeight() { return cfg == nullptr ? 560.0f : cfg->Height; }

    // Cizim olcusu: ornek harita (810 birim) ile ayni ekran boyutu
    float VisualUnit() { return Math::Max(0.5f, MapWidth() / 810.0f); }

    // ---------------- Yakinlastirma hesaplari ----------------
    float BaseScale()
    {
        if (Width <= 0 || Height <= 0) return 1.0f;
        return Math::Min(Width / MapWidth(), Height / MapHeight());
    }

    // Haritanin sol ust kosesinin ekrandaki yeri
    PointF Origin(float s)
    {
        return PointF((Width - MapWidth() * s) / 2.0f + panX, (Height - MapHeight() * s) / 2.0f + panY);
    }

    void ClampPan()
    {
        float s = BaseScale() * zoom;
        float maxX = Math::Max(0.0f, (MapWidth() * s - Width) / 2.0f);
        float maxY = Math::Max(0.0f, (MapHeight() * s - Height) / 2.0f);
        panX = Math::Max(-maxX, Math::Min(maxX, panX));
        panY = Math::Max(-maxY, Math::Min(maxY, panY));
    }

    // Ekrandaki bir nokta sabit kalacak sekilde yakinlastir
    void ApplyZoom(float newZoom, PointF screen)
    {
        float s0 = BaseScale() * zoom;
        PointF o0 = Origin(s0);
        float mx = (screen.X - o0.X) / s0;
        float my = (screen.Y - o0.Y) / s0;
        zoom = Math::Max(1.0f, Math::Min(6.0f, newZoom));
        float s1 = BaseScale() * zoom;
        panX = screen.X - mx * s1 - (Width - MapWidth() * s1) / 2.0f;
        panY = screen.Y - my * s1 - (Height - MapHeight() * s1) / 2.0f;
        ClampPan();
    }

    void StartZoom(float target, PointF anchor)
    {
        zoomTarget = Math::Max(1.0f, Math::Min(6.0f, target));
        zoomAnchor = anchor;
        zoomTimer->Start();
    }

    void OnZoomTick(Object^ sender, EventArgs^ e)
    {
        float next = zoom + (zoomTarget - zoom) * 0.28f;
        if (Math::Abs(zoomTarget - next) < 0.01f) next = zoomTarget;
        ApplyZoom(next, zoomAnchor);
        if (next == zoomTarget)
        {
            zoomTimer->Stop();
            if (zoom <= 1.0f) { panX = 0.0f; panY = 0.0f; }
        }
        Invalidate();
    }

    int ButtonAt(float x, float y)
    {
        if (btnPlus.Contains(x, y)) return 1;
        if (btnMinus.Contains(x, y)) return 2;
        if (btnFit.Contains(x, y)) return 3;
        return 0;
    }

    // Sag altta yuvarlak +, -, sigdir dugmeleri
    void PaintZoomButtons(Graphics^ g)
    {
        float w = 40.0f;
        float x = Width - w - 14.0f;
        float y = Height - 3.0f * w - 26.0f;
        btnPlus = RectangleF(x, y, w, w);
        btnMinus = RectangleF(x, y + w, w, w);
        btnFit = RectangleF(x, y + 2.0f * w + 10.0f, w, w);
        Color navy = Color::FromArgb(24, 39, 71);
        GraphicsPath^ stack = RoundRect(RectangleF(x, y, w, 2.0f * w), 14.0f);
        g->FillPath(gcnew SolidBrush(Color::FromArgb(30, 24, 39, 71)), RoundRect(RectangleF(x, y + 2.0f, w, 2.0f * w), 14.0f));
        g->FillPath(gcnew SolidBrush(Color::White), stack);
        if (hoverButton == 1) g->FillPath(gcnew SolidBrush(Color::FromArgb(236, 240, 248)), RoundRect(RectangleF(x + 3.0f, y + 3.0f, w - 6.0f, w - 6.0f), 11.0f));
        if (hoverButton == 2) g->FillPath(gcnew SolidBrush(Color::FromArgb(236, 240, 248)), RoundRect(RectangleF(x + 3.0f, y + w + 3.0f, w - 6.0f, w - 6.0f), 11.0f));
        g->DrawLine(gcnew Pen(Color::FromArgb(226, 224, 236), 1.0f), x + 8.0f, y + w, x + w - 8.0f, y + w);
        Pen^ p = gcnew Pen(zoom >= 6.0f ? Color::FromArgb(180, 186, 200) : navy, 2.4f);
        p->StartCap = LineCap::Round;
        p->EndCap = LineCap::Round;
        float cx = x + w / 2.0f;
        g->DrawLine(p, cx - 7.0f, y + w / 2.0f, cx + 7.0f, y + w / 2.0f);
        g->DrawLine(p, cx, y + w / 2.0f - 7.0f, cx, y + w / 2.0f + 7.0f);
        p->Color = zoom <= 1.0f ? Color::FromArgb(180, 186, 200) : navy;
        g->DrawLine(p, cx - 7.0f, y + 1.5f * w, cx + 7.0f, y + 1.5f * w);
        // sigdir (tum harita)
        g->FillPath(gcnew SolidBrush(Color::FromArgb(30, 24, 39, 71)), RoundRect(RectangleF(btnFit.X, btnFit.Y + 2.0f, w, w), 14.0f));
        g->FillPath(gcnew SolidBrush(hoverButton == 3 ? Color::FromArgb(236, 240, 248) : Color::White), RoundRect(btnFit, 14.0f));
        p->Color = zoom <= 1.0f ? Color::FromArgb(180, 186, 200) : navy;
        p->Width = 2.0f;
        float a = 6.0f;
        float fx = btnFit.X + w / 2.0f;
        float fy = btnFit.Y + w / 2.0f;
        g->DrawLines(p, gcnew cli::array<PointF> { PointF(fx - a, fy - a + 4.0f), PointF(fx - a, fy - a), PointF(fx - a + 4.0f, fy - a) });
        g->DrawLines(p, gcnew cli::array<PointF> { PointF(fx + a - 4.0f, fy - a), PointF(fx + a, fy - a), PointF(fx + a, fy - a + 4.0f) });
        g->DrawLines(p, gcnew cli::array<PointF> { PointF(fx - a, fy + a - 4.0f), PointF(fx - a, fy + a), PointF(fx - a + 4.0f, fy + a) });
        g->DrawLines(p, gcnew cli::array<PointF> { PointF(fx + a - 4.0f, fy + a), PointF(fx + a, fy + a), PointF(fx + a, fy + a - 4.0f) });
        delete p;
        if (zoom > 1.01f)
        {
            String^ z = String::Format(L"%{0:0}", zoom * 100.0f);
            System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI", 8.0f, FontStyle::Bold);
            SizeF zs = g->MeasureString(z, f);
            RectangleF chip = RectangleF(x + w / 2.0f - zs.Width / 2.0f - 7.0f, y - 30.0f, zs.Width + 14.0f, 22.0f);
            g->FillPath(gcnew SolidBrush(Color::FromArgb(235, 255, 255, 255)), RoundRect(chip, 11.0f));
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            g->DrawString(z, f, gcnew SolidBrush(navy), chip, sf);
            delete f;
        }
    }

    // Sol altta mini pusula (K = Kuzey)
    void PaintCompass(Graphics^ g, float bottom)
    {
        float r = 24.0f;
        float cx = 14.0f + r;
        float cy = bottom - 14.0f - r;
        Color navy = Color::FromArgb(24, 39, 71);
        g->FillEllipse(gcnew SolidBrush(Color::FromArgb(30, 24, 39, 71)), cx - r, cy - r + 2.0f, 2.0f * r, 2.0f * r);
        g->FillEllipse(gcnew SolidBrush(Color::FromArgb(245, 255, 255, 255)), cx - r, cy - r, 2.0f * r, 2.0f * r);
        g->DrawEllipse(gcnew Pen(Color::FromArgb(226, 224, 236), 1.0f), cx - r, cy - r, 2.0f * r, 2.0f * r);
        // ince isaretler (D, B, G yonleri)
        Pen^ tick = gcnew Pen(Color::FromArgb(190, 196, 214), 1.5f);
        g->DrawLine(tick, cx + r - 6.0f, cy, cx + r - 2.0f, cy);
        g->DrawLine(tick, cx - r + 2.0f, cy, cx - r + 6.0f, cy);
        g->DrawLine(tick, cx, cy + r - 6.0f, cx, cy + r - 2.0f);
        delete tick;
        // igne: kuzey mercan, guney lacivert
        float n = r - 9.0f;
        g->FillPolygon(gcnew SolidBrush(Color::FromArgb(226, 85, 62)), gcnew cli::array<PointF> {
            PointF(cx, cy - n), PointF(cx + 5.0f, cy), PointF(cx - 5.0f, cy) });
        g->FillPolygon(gcnew SolidBrush(navy), gcnew cli::array<PointF> {
            PointF(cx, cy + n), PointF(cx + 5.0f, cy), PointF(cx - 5.0f, cy) });
        g->FillEllipse(gcnew SolidBrush(Color::White), cx - 2.0f, cy - 2.0f, 4.0f, 4.0f);
        System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI", 7.5f, FontStyle::Bold);
        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        RectangleF kr = RectangleF(cx - 10.0f, cy - r - 16.0f, 20.0f, 16.0f);
        g->FillPath(gcnew SolidBrush(Color::FromArgb(235, 255, 255, 255)), RoundRect(kr, 8.0f));
        g->DrawString(L"K", f, gcnew SolidBrush(Color::FromArgb(226, 85, 62)), kr, sf);
        delete f;
    }

    static float PathLength(List<PointF>^ pts)
    {
        float len = 0;
        for (int i = 1; i < pts->Count; i++)
        {
            float dx = pts[i].X - pts[i - 1].X;
            float dy = pts[i].Y - pts[i - 1].Y;
            len += (float)Math::Sqrt(dx * dx + dy * dy);
        }
        return len;
    }

    static PointF PointAt(List<PointF>^ pts, float dist)
    {
        for (int i = 1; i < pts->Count; i++)
        {
            PointF a = pts[i - 1];
            PointF b = pts[i];
            float dx = b.X - a.X;
            float dy = b.Y - a.Y;
            float seg = (float)Math::Sqrt(dx * dx + dy * dy);
            if (seg > 0 && dist <= seg)
                return PointF(a.X + dx * dist / seg, a.Y + dy * dist / seg);
            dist -= seg;
        }
        return pts[pts->Count - 1];
    }

    static GraphicsPath^ RoundRect(RectangleF r, float rad)
    {
        float d = Math::Max(1.0f, Math::Min(rad * 2, Math::Min(r.Width, r.Height)));
        GraphicsPath^ p = gcnew GraphicsPath();
        p->AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
        p->AddArc(r.Right - d, r.Y, d, d, 270.0f, 90.0f);
        p->AddArc(r.Right - d, r.Bottom - d, d, d, 0.0f, 90.0f);
        p->AddArc(r.X, r.Bottom - d, d, d, 90.0f, 90.0f);
        p->CloseFigure();
        return p;
    }

    static void FillCircle(Graphics^ g, Brush^ b, float cx, float cy, float r)
    {
        g->FillEllipse(b, cx - r, cy - r, 2 * r, 2 * r);
    }

    static void FillPin(Graphics^ g, Brush^ b, float x, float cy, float r, float tipY)
    {
        float d = tipY - cy;
        float k = r / d;
        float sx = r * (float)Math::Sqrt(1.0 - k * k);
        float sy = r * k;
        g->FillEllipse(b, x - r, cy - r, 2 * r, 2 * r);
        g->FillPolygon(b, gcnew cli::array<PointF> {
            PointF(x - sx, cy + sy), PointF(x + sx, cy + sy), PointF(x, tipY) });
    }

    static void DrawPin(Graphics^ g, float x, float tipY, float v)
    {
        SolidBrush^ white = gcnew SolidBrush(Color::White);
        SolidBrush^ coral = gcnew SolidBrush(Color::FromArgb(255, 134, 94));
        float cy = tipY - 33.0f * v;
        FillPin(g, white, x, cy, 20.0f * v, tipY + 3.0f * v);
        FillPin(g, coral, x, cy, 17.0f * v, tipY);
        FillCircle(g, white, x, cy, 6.0f * v);
    }

    static void DrawChip(Graphics^ g, RectangleF r, Color back, Color border)
    {
        GraphicsPath^ p = RoundRect(r, r.Height / 2.0f);
        g->FillPath(gcnew SolidBrush(back), p);
        if (border.A > 0) g->DrawPath(gcnew Pen(border, 1.0f), p);
    }

    static Color FillOf(CampusReservationNetwork::BuildingKind k)
    {
        switch (k)
        {
        case CampusReservationNetwork::BuildingKind::Faculty: return Color::FromArgb(13, 118, 108);
        case CampusReservationNetwork::BuildingKind::Library: return Color::FromArgb(141, 123, 229);
        case CampusReservationNetwork::BuildingKind::Cafeteria: return Color::FromArgb(255, 214, 107);
        case CampusReservationNetwork::BuildingKind::Sports: return Color::FromArgb(255, 138, 101);
        case CampusReservationNetwork::BuildingKind::Parking: return Color::FromArgb(77, 175, 133);
        case CampusReservationNetwork::BuildingKind::LockerHall: return Color::FromArgb(108, 92, 196);
        default: return Color::FromArgb(190, 196, 214);
        }
    }

    static Color TextOf(CampusReservationNetwork::BuildingKind k)
    {
        if (k == CampusReservationNetwork::BuildingKind::Faculty || k == CampusReservationNetwork::BuildingKind::Library ||
            k == CampusReservationNetwork::BuildingKind::LockerHall)
            return Color::White;
        return Color::FromArgb(24, 39, 71);
    }

    bool IsRoadPoint(String^ id)
    {
        CampusReservationNetwork::CampusPoint^ p = cfg->Find(id);
        return p != nullptr && (p->Kind == CampusReservationNetwork::PointKind::Junction || p->Kind == CampusReservationNetwork::PointKind::Gate);
    }

protected:
    virtual void OnMouseWheel(MouseEventArgs^ e) override
    {
        Panel::OnMouseWheel(e);
        HandledMouseEventArgs^ he = dynamic_cast<HandledMouseEventArgs^>(e);
        if (he != nullptr) he->Handled = true;   // sayfa kaymasin, harita yakinlassin
        float factor = (e->Delta > 0) ? 1.35f : (1.0f / 1.35f);
        StartZoom(zoomTarget * factor, PointF((float)e->X, (float)e->Y));
    }

    virtual void OnMouseDoubleClick(MouseEventArgs^ e) override
    {
        Panel::OnMouseDoubleClick(e);
        if (ButtonAt((float)e->X, (float)e->Y) != 0) return;
        StartZoom(zoomTarget * 1.8f, PointF((float)e->X, (float)e->Y));
    }

    virtual void OnMouseDown(MouseEventArgs^ e) override
    {
        Panel::OnMouseDown(e);
        Focus();
        if (e->Button != System::Windows::Forms::MouseButtons::Left) return;
        int b = ButtonAt((float)e->X, (float)e->Y);
        if (b == 1) { StartZoom(zoomTarget * 1.5f, PointF(Width / 2.0f, Height / 2.0f)); return; }
        if (b == 2) { StartZoom(zoomTarget / 1.5f, PointF(Width / 2.0f, Height / 2.0f)); return; }
        if (b == 3) { StartZoom(1.0f, PointF(Width / 2.0f, Height / 2.0f)); return; }
        dragging = true;
        dragMoved = false;
        dragStart = e->Location;
        panStart = PointF(panX, panY);
    }

    virtual void OnMouseUp(MouseEventArgs^ e) override
    {
        Panel::OnMouseUp(e);
        dragging = false;
        if (Cursor == Cursors::SizeAll) Cursor = Cursors::Default;
    }

    virtual void OnSizeChanged(EventArgs^ e) override
    {
        Panel::OnSizeChanged(e);
        ClampPan();
    }

    virtual void OnMouseClick(MouseEventArgs^ e) override
    {
        Panel::OnMouseClick(e);
        if (dragMoved) return;
        if (!devView) return;
        bool want = devAStar;
        if (pillDijkstra.Contains((float)e->X, (float)e->Y)) want = false;
        else if (pillAStar.Contains((float)e->X, (float)e->Y)) want = true;
        else return;
        if (want == devAStar) return;
        devAStar = want;
        Invalidate();
        AlgorithmChanged(this, EventArgs::Empty);
    }

    virtual void OnMouseMove(MouseEventArgs^ e) override
    {
        Panel::OnMouseMove(e);
        if (dragging)
        {
            int dx = e->X - dragStart.X;
            int dy = e->Y - dragStart.Y;
            if (Math::Abs(dx) + Math::Abs(dy) > 3) dragMoved = true;
            if (dragMoved && zoom > 1.0f)
            {
                panX = panStart.X + dx;
                panY = panStart.Y + dy;
                ClampPan();
                Cursor = Cursors::SizeAll;
                Invalidate();
            }
            return;
        }
        int hb = ButtonAt((float)e->X, (float)e->Y);
        if (hb != hoverButton) { hoverButton = hb; Invalidate(); }
        bool over = hb != 0 || (devView && (pillDijkstra.Contains((float)e->X, (float)e->Y) || pillAStar.Contains((float)e->X, (float)e->Y)));
        Cursor = over ? Cursors::Hand : Cursors::Default;
    }

    virtual void OnMouseLeave(EventArgs^ e) override
    {
        Panel::OnMouseLeave(e);
        if (hoverButton != 0) { hoverButton = 0; Invalidate(); }
    }

    virtual void OnPaint(PaintEventArgs^ e) override
    {
        Graphics^ g = e->Graphics;
        g->SmoothingMode = SmoothingMode::AntiAlias;
        g->TextRenderingHint = TextRenderingHint::AntiAliasGridFit;
        g->InterpolationMode = InterpolationMode::HighQualityBicubic;

        Color cream = Color::FromArgb(255, 251, 244);
        Color navy = Color::FromArgb(24, 39, 71);
        Color purple = Color::FromArgb(141, 123, 229);
        g->Clear(cream);
        GraphicsPath^ bg = RoundRect(RectangleF(0, 0, (float)Width, (float)Height), 14.0f);
        g->FillPath(gcnew SolidBrush(Color::FromArgb(188, 234, 213)), bg);
        g->SetClip(bg);
        if (cfg == nullptr) { Panel::OnPaint(e); return; }

        // Haritayi panele sigdir (yakinlastirma ve kaydirma dahil)
        float W = MapWidth();
        float H = MapHeight();
        ClampPan();
        float s = BaseScale() * zoom;
        PointF origin = Origin(s);
        g->TranslateTransform(origin.X, origin.Y);
        g->ScaleTransform(s, s);
        float v = VisualUnit();
        bool hasImage = mapImage != nullptr;

        StringFormat^ sf = gcnew StringFormat();
        sf->Alignment = StringAlignment::Center;
        sf->LineAlignment = StringAlignment::Center;
        System::Drawing::Font^ nameFont = gcnew System::Drawing::Font(L"Segoe UI", 10.0f * v, FontStyle::Bold);
        System::Drawing::Font^ tiny = gcnew System::Drawing::Font(L"Segoe UI", 7.5f * v, FontStyle::Bold);

        // 1) Plan resmi
        if (hasImage) g->DrawImage(mapImage, 0.0f, 0.0f, W, H);

        // 2) Yollar (plan resmi varsa resimde zaten gorunur; yalnizca gelistirici modunda cizilir)
        if (!hasImage || devView)
        {
            for each (CampusReservationNetwork::CampusRoad^ r in cfg->Roads)
            {
                PointF a = NodePoint(r->A);
                PointF b = NodePoint(r->B);
                if (r->Stairs)
                {
                    Pen^ stair = gcnew Pen(Color::FromArgb(150, 120, 96), 3.0f * v);
                    stair->DashPattern = gcnew cli::array<float> { 2.0f, 2.0f };
                    g->DrawLine(stair, a, b);
                    RectangleF tag = RectangleF((a.X + b.X) / 2.0f - 34.0f * v, (a.Y + b.Y) / 2.0f - 9.0f * v, 68.0f * v, 18.0f * v);
                    DrawChip(g, tag, Color::FromArgb(240, 255, 255, 255), Color::FromArgb(150, 120, 96));
                    g->DrawString(L"merdiven", tiny, gcnew SolidBrush(Color::FromArgb(120, 90, 66)), tag, sf);
                }
                else
                {
                    bool isMainRoad = IsRoadPoint(r->A) && IsRoadPoint(r->B);
                    Color c = cream;
                    if (hasImage) c = Color::FromArgb(150, 255, 134, 94);
                    Pen^ road = gcnew Pen(c, (isMainRoad ? 24.0f : 9.0f) * v);
                    if (hasImage) road->Width = 4.0f * v;
                    road->StartCap = LineCap::Round;
                    road->EndCap = LineCap::Round;
                    g->DrawLine(road, a, b);
                }
            }
        }

        // 3) Binalar
        for each (CampusReservationNetwork::CampusPoint^ p in cfg->Points)
        {
            if (p->Kind != CampusReservationNetwork::PointKind::Building) continue;
            if (!hasImage && !p->Box.IsEmpty)
            {
                Color fill = FillOf(p->Category);
                RectangleF r = p->Box;
                RectangleF shadow = RectangleF(r.X, r.Y + 10.0f * v, r.Width, r.Height);
                g->FillPath(gcnew SolidBrush(ControlPaint::Dark(fill, 0.15f)), RoundRect(shadow, 14.0f * v));
                g->FillPath(gcnew SolidBrush(fill), RoundRect(r, 14.0f * v));
                g->DrawString(CampusReservationNetwork::CampusConfig::ShortName(p->Name), nameFont, gcnew SolidBrush(TextOf(p->Category)), r, sf);
            }
            else
            {
                // Plan resminde bina adi kucuk etiketle
                SizeF size = g->MeasureString(CampusReservationNetwork::CampusConfig::ShortName(p->Name), tiny);
                RectangleF chip = RectangleF(p->X - size.Width / 2.0f - 8.0f * v, p->Y - 30.0f * v, size.Width + 16.0f * v, 20.0f * v);
                DrawChip(g, chip, Color::FromArgb(235, 255, 255, 255), FillOf(p->Category));
                g->DrawString(CampusReservationNetwork::CampusConfig::ShortName(p->Name), tiny, gcnew SolidBrush(navy), chip, sf);
                FillCircle(g, gcnew SolidBrush(FillOf(p->Category)), p->X, p->Y, 5.0f * v);
            }
        }

        // 4) Takas dolaplari ve girisler
        for each (CampusReservationNetwork::CampusPoint^ p in cfg->Points)
        {
            if (p->Kind == CampusReservationNetwork::PointKind::Locker)
            {
                RectangleF box = RectangleF(p->X - 11.0f * v, p->Y - 11.0f * v, 22.0f * v, 22.0f * v);
                g->FillPath(gcnew SolidBrush(Color::FromArgb(108, 92, 196)), RoundRect(box, 5.0f * v));
                g->DrawString(L"D", tiny, gcnew SolidBrush(Color::White), box, sf);
            }
            else if (p->Kind == CampusReservationNetwork::PointKind::Gate)
            {
                SizeF size = g->MeasureString(p->Name, tiny);
                RectangleF chip = RectangleF(p->X - size.Width / 2.0f - 8.0f * v, p->Y - 10.0f * v, size.Width + 16.0f * v, 20.0f * v);
                DrawChip(g, chip, navy, Color::Transparent);
                g->DrawString(p->Name, tiny, gcnew SolidBrush(Color::White), chip, sf);
            }
        }

        // 5) Gelistirici: grafin tum dugumleri
        if (devView)
        {
            SolidBrush^ dot = gcnew SolidBrush(Color::FromArgb(90, 24, 39, 71));
            for each (KeyValuePair<String^, PointF> n in nodePts)
                FillCircle(g, dot, n.Value.X, n.Value.Y, 3.0f * v);
        }

        // 6) Rota
        List<PointF>^ route = RoutePoints();
        bool routeReady = reveal >= visitedIds->Count;
        if (routeReady && route->Count >= 2)
        {
            Pen^ pen = gcnew Pen(Color::FromArgb(255, 134, 94), 7.0f * v);
            pen->DashCap = DashCap::Round;
            pen->LineJoin = LineJoin::Round;
            pen->DashPattern = gcnew cli::array<float> { 0.8f, 1.7f };
            g->DrawLines(pen, route->ToArray());
        }

        // 7) Gelistirici: algoritmanin gezdigi dugumler (sirayla numarali)
        if (devView)
        {
            System::Drawing::Font^ numFont = gcnew System::Drawing::Font(L"Segoe UI", 7.0f * v, FontStyle::Bold);
            for (int i = 0; i < reveal && i < visitedIds->Count; i++)
            {
                PointF p = NodePoint(visitedIds[i]);
                FillCircle(g, gcnew SolidBrush(Color::White), p.X, p.Y, 10.5f * v);
                FillCircle(g, gcnew SolidBrush(Color::FromArgb(225, purple)), p.X, p.Y, 9.0f * v);
                g->DrawString(Convert::ToString(i + 1), numFont, gcnew SolidBrush(Color::White),
                    RectangleF(p.X - 10.0f * v, p.Y - 9.0f * v, 20.0f * v, 18.0f * v), sf);
            }
        }

        if (routeReady && route->Count >= 2)
        {
            PointF a = route[0];
            FillCircle(g, gcnew SolidBrush(Color::White), a.X, a.Y, 11.0f * v);
            g->DrawEllipse(gcnew Pen(navy, 4.0f * v), a.X - 11.0f * v, a.Y - 11.0f * v, 22.0f * v, 22.0f * v);
            PointF b = route[route->Count - 1];
            DrawPin(g, b.X, b.Y, v);
            if (walking)
            {
                PointF w = PointAt(route, walkDist);
                FillCircle(g, gcnew SolidBrush(Color::White), w.X, w.Y, 12.0f * v);
                FillCircle(g, gcnew SolidBrush(navy), w.X, w.Y, 8.0f * v);
            }
        }

        // 8) Gelistirici: algoritma secimi ve olcum (ekran koordinatinda)
        g->ResetTransform();
        pillDijkstra = RectangleF::Empty;
        pillAStar = RectangleF::Empty;
        if (devView)
        {
            System::Drawing::Font^ ui = gcnew System::Drawing::Font(L"Segoe UI", 9.0f, FontStyle::Bold);
            System::Drawing::Font^ uiSmall = gcnew System::Drawing::Font(L"Segoe UI", 8.5f, FontStyle::Regular);
            SizeF d1 = g->MeasureString(L"Dijkstra", ui);
            SizeF d2 = g->MeasureString(L"A*", ui);
            float w1 = d1.Width + 24.0f;
            float w2 = d2.Width + 28.0f;
            DrawChip(g, RectangleF(14.0f, 14.0f, w1 + w2 + 8.0f, 36.0f), Color::FromArgb(245, 255, 255, 255), Color::FromArgb(40, navy));
            pillDijkstra = RectangleF(18.0f, 18.0f, w1, 28.0f);
            pillAStar = RectangleF(18.0f + w1, 18.0f, w2, 28.0f);
            DrawChip(g, devAStar ? pillAStar : pillDijkstra, navy, Color::Transparent);
            g->DrawString(L"Dijkstra", ui, gcnew SolidBrush(devAStar ? navy : Color::White), pillDijkstra, sf);
            g->DrawString(L"A*", ui, gcnew SolidBrush(devAStar ? Color::White : navy), pillAStar, sf);

            if (visitedIds->Count > 0)
            {
                String^ line1 = String::Format(L"{0} \u00b7 {1} d\u00fc\u011f\u00fcm gezildi \u00b7 {2:0} m \u00b7 {3:0.0} \u00b5s", algoName, visitedCount, meters, micros);
                String^ line2 = L"Mor numaralar: algoritman\u0131n bakt\u0131\u011f\u0131 s\u0131ra (yaln\u0131zca geli\u015ftirici modunda)";
                SizeF s1 = g->MeasureString(line1, ui);
                SizeF s2 = g->MeasureString(line2, uiSmall);
                float bw = Math::Max(s1.Width, s2.Width) + 24.0f;
                RectangleF box = RectangleF(76.0f, (float)Height - 62.0f, bw, 48.0f);
                g->FillPath(gcnew SolidBrush(Color::FromArgb(240, 255, 255, 255)), RoundRect(box, 12.0f));
                g->DrawString(line1, ui, gcnew SolidBrush(navy), box.X + 12.0f, box.Y + 7.0f);
                g->DrawString(line2, uiSmall, gcnew SolidBrush(Color::FromArgb(108, 92, 196)), box.X + 12.0f, box.Y + 26.0f);
            }
        }

        // 9) Yakinlastirma dugmeleri ve pusula (ekran koordinatinda, her zaman)
        PaintZoomButtons(g);
        PaintCompass(g, (float)Height);

        Panel::OnPaint(e);
    }
};
