#pragma once
// =====================================================================
//  UiDialogs.h  -  Kampus Agi modern pencereleri ve menu cizimi
//  - ModernDialog: kenarliksiz, yuvarlak koseli, golgeli, renkli baslikli pencere
//  - PillButton / FieldBox: yuvarlak dugme ve yuvarlak giris kutusu
//  - CodeDialog: 6 kutulu dogrulama kodu (yanlis kodda titrer)
//  - PickDialog: aramali, renkli bolum / fakulte listesi
//  - TextDialog, PasswordDialog (guc cubugu), UiDialogs::Show (bilgi / uyari)
//  - ModernMenuRenderer: profil ve bildirim menuleri (yuvarlak, ikonlu, anahtarli)
//  Windows 11'de koseler DWM ile yuvarlanir, Windows 10'da Region kullanilir.
// =====================================================================

#include "UiTheme.h"

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    public ref class UiNative abstract sealed
    {
    public:
        [System::Runtime::InteropServices::DllImport("dwmapi.dll")]
        static int DwmSetWindowAttribute(System::IntPtr hwnd, int attr, int* value, int size);

        [System::Runtime::InteropServices::DllImport("user32.dll", CharSet = System::Runtime::InteropServices::CharSet::Unicode, EntryPoint = "SendMessageW")]
        static System::IntPtr SendMessage(System::IntPtr hWnd, int msg, System::IntPtr wParam, System::String^ lParam);
    };

    // ------------------------------------------------------------------
    //  Ortak renkler ve cizim yardimcilari
    // ------------------------------------------------------------------
    public ref class UiStyle abstract sealed
    {
    private:
        static Color accent;
        static bool hasAccent;
        static int dwmState;     // 0 denenmedi, 1 calisiyor, 2 yok (Windows 10)

    public:
        static Color Accent() { return hasAccent ? accent : UiTheme::Teal(); }
        static void SetAccent(Color c) { accent = c; hasAccent = true; }
        static Color Navy() { return UiTheme::Argb(24, 39, 71); }
        static Color Gray() { return UiTheme::Argb(107, 114, 128); }
        static Color Cream() { return UiTheme::Argb(255, 251, 244); }
        static Color Coral() { return UiTheme::Argb(226, 85, 62); }
        static Color FieldFill() { return UiTheme::Argb(247, 246, 252); }
        static Color Line() { return UiTheme::Argb(226, 224, 236); }

        static Color Mix(Color a, Color b, float t)
        {
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            return Color::FromArgb(
                (int)(a.R + (b.R - a.R) * t),
                (int)(a.G + (b.G - a.G) * t),
                (int)(a.B + (b.B - a.B) * t));
        }
        static Color AccentText() { return Mix(Accent(), Navy(), 0.22f); }
        static Color AccentTint(float t) { return Mix(Accent(), Color::White, t); }

        static GraphicsPath^ Round(RectangleF r, float radius)
        {
            GraphicsPath^ p = gcnew GraphicsPath();
            float d = radius * 2.0f;
            if (d > r.Width) d = r.Width;
            if (d > r.Height) d = r.Height;
            if (d < 1.0f) { p->AddRectangle(r); return p; }
            p->AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
            p->AddArc(r.Right - d, r.Y, d, d, 270.0f, 90.0f);
            p->AddArc(r.Right - d, r.Bottom - d, d, d, 0.0f, 90.0f);
            p->AddArc(r.X, r.Bottom - d, d, d, 90.0f, 90.0f);
            p->CloseFigure();
            return p;
        }

        static void FillRound(Graphics^ g, Color c, RectangleF r, float radius)
        {
            GraphicsPath^ p = Round(r, radius);
            SolidBrush^ b = gcnew SolidBrush(c);
            g->FillPath(b, p);
            delete b;
            delete p;
        }

        static void DrawRound(Graphics^ g, Color c, float width, RectangleF r, float radius)
        {
            GraphicsPath^ p = Round(r, radius);
            Pen^ pen = gcnew Pen(c, width);
            g->DrawPath(pen, p);
            delete pen;
            delete p;
        }

        // Windows'un ikon yazitipi (Segoe MDL2 Assets). Yoksa nullptr.
        static System::Drawing::Font^ IconFont(float size)
        {
            System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe MDL2 Assets", size);
            if (String::Equals(f->Name, L"Segoe MDL2 Assets")) return f;
            delete f;
            return nullptr;
        }

        static void DrawIcon(Graphics^ g, wchar_t glyph, String^ fallback, RectangleF r, Color c, float size)
        {
            StringFormat^ sf = gcnew StringFormat();
            sf->Alignment = StringAlignment::Center;
            sf->LineAlignment = StringAlignment::Center;
            SolidBrush^ b = gcnew SolidBrush(c);
            System::Drawing::Text::TextRenderingHint old = g->TextRenderingHint;
            g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAliasGridFit;
            System::Drawing::Font^ f = IconFont(size);
            if (f != nullptr)
            {
                RectangleF rr = RectangleF(r.X, r.Y + 1.0f, r.Width, r.Height);
                g->DrawString(gcnew String(glyph, 1), f, b, rr, sf);
                delete f;
            }
            else if (!String::IsNullOrEmpty(fallback))
            {
                System::Drawing::Font^ ff = gcnew System::Drawing::Font(L"Segoe UI Semibold", size);
                g->DrawString(fallback, ff, b, r, sf);
                delete ff;
            }
            g->TextRenderingHint = old;
            delete b;
            delete sf;
        }

        // Menu ikonu: acik renkli yuvarlak kare icinde sembol
        static Bitmap^ IconBitmap(wchar_t glyph, String^ fallback, Color fg, Color bg)
        {
            Bitmap^ bmp = gcnew Bitmap(26, 26);
            Graphics^ g = Graphics::FromImage(bmp);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->Clear(Color::Transparent);
            FillRound(g, bg, RectangleF(0.0f, 0.0f, 25.0f, 25.0f), 8.0f);
            DrawIcon(g, glyph, fallback, RectangleF(0.0f, 0.0f, 26.0f, 26.0f), fg, 11.0f);
            delete g;
            return bmp;
        }

        static Bitmap^ Swatch(Color c)
        {
            Bitmap^ bmp = gcnew Bitmap(26, 26);
            Graphics^ g = Graphics::FromImage(bmp);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->Clear(Color::Transparent);
            SolidBrush^ ring = gcnew SolidBrush(Mix(c, Color::White, 0.75f));
            g->FillEllipse(ring, 1, 1, 23, 23);
            delete ring;
            SolidBrush^ b = gcnew SolidBrush(c);
            g->FillEllipse(b, 5, 5, 15, 15);
            delete b;
            delete g;
            return bmp;
        }

        static void DrawToggle(Graphics^ g, Rectangle r, bool on)
        {
            Color track = on ? Accent() : UiTheme::Argb(214, 212, 226);
            FillRound(g, track, RectangleF((float)r.X, (float)r.Y, (float)r.Width, (float)r.Height), r.Height / 2.0f);
            int k = r.Height - 4;
            int kx = on ? r.Right - k - 2 : r.X + 2;
            SolidBrush^ knob = gcnew SolidBrush(Color::White);
            g->FillEllipse(knob, kx, r.Y + 2, k, k);
            delete knob;
        }

        static bool DwmRounded() { return dwmState == 1; }

        // Yuvarlak kose: Windows 11'de DWM (puruzsuz + golge), degilse Region
        static void RoundWindow(Control^ c, int radius)
        {
            if (c == nullptr || !c->IsHandleCreated) return;
            if (dwmState != 2)
            {
                try
                {
                    int pref = 2;   // DWMWCP_ROUND
                    int hr = UiNative::DwmSetWindowAttribute(c->Handle, 33, &pref, 4);
                    dwmState = (hr == 0) ? 1 : 2;
                }
                catch (Exception^) { dwmState = 2; }
            }
            if (dwmState == 2 && c->Width > 0 && c->Height > 0)
            {
                GraphicsPath^ p = Round(RectangleF(0.0f, 0.0f, (float)c->Width, (float)c->Height), (float)radius);
                c->Region = gcnew System::Drawing::Region(p);
                delete p;
            }
        }

        static void OnRoundWindowEvent(Object^ sender, EventArgs^ e)
        {
            RoundWindow(dynamic_cast<Control^>(sender), 12);
        }

        static void Cue(TextBox^ t, String^ text)
        {
            try { UiNative::SendMessage(t->Handle, 0x1501, System::IntPtr(1), text); }
            catch (Exception^) {}
        }

        // Arama icin: kucuk harf + Turkce harfler sade ("Muhendislik" -> "muhendislik")
        static String^ Fold(String^ s)
        {
            if (s == nullptr) return L"";
            String^ t = s->ToLower(gcnew System::Globalization::CultureInfo(L"tr-TR"));
            System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
            for (int i = 0; i < t->Length; i++)
            {
                wchar_t c = t[i];
                switch (c)
                {
                case L'\u00e7': sb->Append(L'c'); break;
                case L'\u011f': sb->Append(L'g'); break;
                case L'\u0131': sb->Append(L'i'); break;
                case L'\u00f6': sb->Append(L'o'); break;
                case L'\u015f': sb->Append(L's'); break;
                case L'\u00fc': sb->Append(L'u'); break;
                case L'\u00e2': sb->Append(L'a'); break;
                case L'\u00ee': sb->Append(L'i'); break;
                case L'\u00fb': sb->Append(L'u'); break;
                default: sb->Append(c); break;
                }
            }
            return sb->ToString();
        }
    };

    // ------------------------------------------------------------------
    //  Yuvarlak dugme
    // ------------------------------------------------------------------
    public ref class PillButton : public Button
    {
    public:
        bool Primary;
        Color Tone;          // bos ise tema rengi

        PillButton()
        {
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer, true);
            this->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->FlatAppearance->BorderSize = 0;
            this->Cursor = Cursors::Hand;
            this->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.0f);
            this->Size = System::Drawing::Size(120, 40);
            Tone = Color::Empty;
        }

    protected:
        virtual void OnMouseEnter(EventArgs^ e) override { hover = true; Invalidate(); Button::OnMouseEnter(e); }
        virtual void OnMouseLeave(EventArgs^ e) override { hover = false; down = false; Invalidate(); Button::OnMouseLeave(e); }
        virtual void OnMouseDown(MouseEventArgs^ e) override { down = true; Invalidate(); Button::OnMouseDown(e); }
        virtual void OnMouseUp(MouseEventArgs^ e) override { down = false; Invalidate(); Button::OnMouseUp(e); }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            Color back = (Parent != nullptr) ? Parent->BackColor : Color::White;
            g->Clear(back);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Color baseTone = Tone.IsEmpty ? UiStyle::Accent() : Tone;
            Color fill = Primary ? UiTheme::ForWhiteText(baseTone) : UiStyle::Mix(baseTone, Color::White, 0.86f);
            Color text = Primary ? Color::White : UiStyle::Mix(baseTone, UiStyle::Navy(), 0.22f);
            if (!Enabled)
            {
                fill = UiTheme::Argb(228, 228, 236);
                text = UiTheme::Argb(150, 155, 170);
            }
            else if (down) fill = UiStyle::Mix(fill, UiStyle::Navy(), 0.18f);
            else if (hover) fill = UiStyle::Mix(fill, UiStyle::Navy(), 0.08f);
            UiStyle::FillRound(g, fill, RectangleF(0.5f, 0.5f, Width - 1.0f, Height - 1.0f), (Height - 1) / 2.0f);
            if (Focused && Primary)
                UiStyle::DrawRound(g, UiStyle::Mix(fill, Color::White, 0.45f), 1.5f, RectangleF(2.5f, 2.5f, Width - 5.0f, Height - 5.0f), (Height - 5) / 2.0f);
            TextRenderer::DrawText(g, Text, Font, ClientRectangle, text,
                TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine);
        }

    private:
        bool hover;
        bool down;
    };

    // ------------------------------------------------------------------
    //  Yuvarlak giris kutusu (solda ikon, sifrede sagda goz)
    // ------------------------------------------------------------------
    public ref class FieldBox : public Panel
    {
    public:
        TextBox^ Box;

        FieldBox(int width, wchar_t glyph, bool password)
        {
            this->glyph = glyph;
            this->password = password;
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw, true);
            this->Size = System::Drawing::Size(width, 46);
            this->BackColor = Color::White;
            this->Cursor = Cursors::IBeam;

            int left = (glyph != 0) ? 42 : 16;
            int right = password ? 44 : 16;
            Box = gcnew TextBox();
            Box->BorderStyle = System::Windows::Forms::BorderStyle::None;
            Box->Font = gcnew System::Drawing::Font(L"Segoe UI", 11.0f);
            Box->BackColor = UiStyle::FieldFill();
            Box->ForeColor = UiStyle::Navy();
            Box->Location = Point(left, 12);
            Box->Width = width - left - right;
            if (password) Box->UseSystemPasswordChar = true;
            Box->GotFocus += gcnew EventHandler(this, &FieldBox::OnBoxFocus);
            Box->LostFocus += gcnew EventHandler(this, &FieldBox::OnBoxFocus);
            Box->TextChanged += gcnew EventHandler(this, &FieldBox::OnBoxText);
            Controls->Add(Box);
        }

        property bool Error
        {
            bool get() { return error; }
            void set(bool v) { error = v; Invalidate(); }
        }

    protected:
        virtual void OnMouseDown(MouseEventArgs^ e) override
        {
            Panel::OnMouseDown(e);
            if (password && e->X > Width - 44)
            {
                Box->UseSystemPasswordChar = !Box->UseSystemPasswordChar;
                Invalidate();
            }
            Box->Focus();
        }

        virtual void OnMouseMove(MouseEventArgs^ e) override
        {
            Panel::OnMouseMove(e);
            this->Cursor = (password && e->X > Width - 44) ? Cursors::Hand : Cursors::IBeam;
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->Clear(Parent != nullptr ? Parent->BackColor : Color::White);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            bool focused = Box->Focused;
            RectangleF r = RectangleF(1.0f, 1.0f, Width - 2.0f, Height - 2.0f);
            UiStyle::FillRound(g, UiStyle::FieldFill(), r, 12.0f);
            Color border = error ? UiStyle::Coral() : (focused ? UiStyle::Accent() : UiStyle::Line());
            UiStyle::DrawRound(g, border, (focused || error) ? 2.0f : 1.0f, r, 12.0f);
            if (glyph != 0)
                UiStyle::DrawIcon(g, glyph, nullptr, RectangleF(10.0f, 0.0f, 28.0f, (float)Height),
                    focused ? UiStyle::Accent() : UiStyle::Gray(), 12.0f);
            if (password)
            {
                Color eye = Box->UseSystemPasswordChar ? UiStyle::Gray() : UiStyle::Accent();
                UiStyle::DrawIcon(g, (wchar_t)0xE890, L"o", RectangleF(Width - 40.0f, 0.0f, 30.0f, (float)Height), eye, 12.0f);
            }
        }

    private:
        wchar_t glyph;
        bool password;
        bool error;

        void OnBoxFocus(Object^ sender, EventArgs^ e) { Invalidate(); }
        void OnBoxText(Object^ sender, EventArgs^ e) { if (error) { error = false; Invalidate(); } }
    };

    // ------------------------------------------------------------------
    //  Temel pencere: renkli baslik, ikon rozeti, kapatma, surukleme, alt serit
    // ------------------------------------------------------------------
    public ref class ModernDialog : public Form
    {
    public:
        ModernDialog(String^ title, String^ subtitle, wchar_t glyph, Color tone, int width, int bodyHeight)
        {
            this->title = title;
            this->subtitle = subtitle;
            this->glyph = glyph;
            this->tone = tone;
            headerH = 92;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            this->StartPosition = FormStartPosition::CenterParent;
            this->ShowInTaskbar = false;
            this->KeyPreview = true;
            this->BackColor = Color::White;
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.0f);
            this->Text = title;
            this->ClientSize = System::Drawing::Size(width, headerH + bodyHeight + 64);
            SetStyle(ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer | ControlStyles::ResizeRedraw, true);

            titleFont = gcnew System::Drawing::Font(L"Segoe UI Semibold", 14.0f);
            subFont = gcnew System::Drawing::Font(L"Segoe UI", 9.5f);
            closeRect = Rectangle(width - 46, 12, 32, 32);

            footer = gcnew Panel();
            footer->Dock = DockStyle::Bottom;
            footer->Height = 64;
            footer->BackColor = UiStyle::Cream();
            footer->Paint += gcnew PaintEventHandler(this, &ModernDialog::OnFooterPaint);
            Controls->Add(footer);
            nextRight = width - 24;
        }

        property int BodyTop { int get() { return headerH + 20; } }
        property Color Tone { Color get() { return tone; } }

        PillButton^ AddButton(String^ text, bool primary, System::Windows::Forms::DialogResult result)
        {
            PillButton^ b = gcnew PillButton();
            b->Text = text;
            b->Primary = primary;
            b->Tone = tone;
            int w = TextRenderer::MeasureText(text, b->Font).Width + 46;
            if (w < 112) w = 112;
            b->Size = System::Drawing::Size(w, 40);
            b->Location = Point(nextRight - w, 12);
            b->Anchor = AnchorStyles::Top | AnchorStyles::Right;
            if (result != System::Windows::Forms::DialogResult::None) b->DialogResult = result;
            nextRight -= w + 10;
            footer->Controls->Add(b);
            return b;
        }

        Label^ AddText(String^ text, int x, int y, int w, int h, float size, bool bold, Color color)
        {
            Label^ l = gcnew Label();
            l->AutoSize = false;
            l->Text = text;
            l->Location = Point(x, y);
            l->Size = System::Drawing::Size(w, h);
            l->ForeColor = color;
            l->BackColor = Color::White;
            String^ family = L"Segoe UI";
            if (bold) family = L"Segoe UI Semibold";
            l->Font = gcnew System::Drawing::Font(family, size);
            Controls->Add(l);
            return l;
        }

    protected:
        String^ title;
        String^ subtitle;
        wchar_t glyph;
        Color tone;
        int headerH;
        Panel^ footer;

        virtual void OnHandleCreated(EventArgs^ e) override
        {
            Form::OnHandleCreated(e);
            UiStyle::RoundWindow(this, 16);
        }

        property System::Windows::Forms::CreateParams^ CreateParams
        {
            virtual System::Windows::Forms::CreateParams^ get() override
            {
                System::Windows::Forms::CreateParams^ cp = __super::CreateParams;
                cp->ClassStyle |= 0x00020000;   // CS_DROPSHADOW
                return cp;
            }
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            int W = ClientSize.Width;
            Rectangle hr = Rectangle(0, 0, W, headerH);
            Color t0 = UiTheme::ForWhiteText(tone);
            Color c2 = UiStyle::Mix(t0, UiTheme::Argb(108, 92, 196), 0.38f);
            LinearGradientBrush^ lg = gcnew LinearGradientBrush(hr, t0, c2, 15.0f);
            g->FillRectangle(lg, hr);
            delete lg;

            // susler: yari saydam baloncuklar
            SolidBrush^ bub = gcnew SolidBrush(UiTheme::Argb(30, 255, 255, 255));
            g->FillEllipse(bub, W - 130, -46, 140, 140);
            g->FillEllipse(bub, W - 205, 50, 64, 64);
            g->FillEllipse(bub, 150, -26, 46, 46);
            delete bub;
            SolidBrush^ dots = gcnew SolidBrush(UiTheme::Argb(70, 255, 255, 255));
            g->FillEllipse(dots, W - 110, 66, 7, 7);
            g->FillEllipse(dots, W - 240, 22, 5, 5);
            delete dots;

            // ikon rozeti
            SolidBrush^ halo = gcnew SolidBrush(UiTheme::Argb(45, 255, 255, 255));
            g->FillEllipse(halo, 18, (headerH - 64) / 2, 64, 64);
            delete halo;
            SolidBrush^ wb = gcnew SolidBrush(Color::White);
            g->FillEllipse(wb, 24, (headerH - 52) / 2, 52, 52);
            delete wb;
            UiStyle::DrawIcon(g, glyph, L"!", RectangleF(24.0f, (headerH - 52) / 2.0f, 52.0f, 52.0f), tone, 18.0f);

            // baslik
            bool hasSub = !String::IsNullOrEmpty(subtitle);
            TextRenderer::DrawText(g, title, titleFont, Rectangle(94, hasSub ? 18 : 30, W - 150, 32), Color::White,
                TextFormatFlags::Left | TextFormatFlags::VerticalCenter | TextFormatFlags::EndEllipsis | TextFormatFlags::SingleLine);
            if (hasSub)
                TextRenderer::DrawText(g, subtitle, subFont, Rectangle(95, 50, W - 150, 22), UiStyle::Mix(Color::White, tone, 0.16f),
                    TextFormatFlags::Left | TextFormatFlags::VerticalCenter | TextFormatFlags::EndEllipsis | TextFormatFlags::SingleLine);

            // kapatma
            if (hoverClose)
            {
                SolidBrush^ hb = gcnew SolidBrush(UiTheme::Argb(50, 255, 255, 255));
                g->FillEllipse(hb, closeRect);
                delete hb;
            }
            UiStyle::DrawIcon(g, (wchar_t)0xE711, L"x",
                RectangleF((float)closeRect.X, (float)closeRect.Y, (float)closeRect.Width, (float)closeRect.Height), Color::White, 10.0f);

            if (!UiStyle::DwmRounded())
                UiStyle::DrawRound(g, UiStyle::Line(), 1.0f, RectangleF(0.5f, 0.5f, W - 1.0f, ClientSize.Height - 1.0f), 16.0f);
        }

        virtual void OnMouseDown(MouseEventArgs^ e) override
        {
            Form::OnMouseDown(e);
            if (e->Button != System::Windows::Forms::MouseButtons::Left) return;
            if (closeRect.Contains(e->Location))
            {
                this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
                return;
            }
            if (e->Y < headerH) { dragging = true; dragFrom = e->Location; }
        }

        virtual void OnMouseMove(MouseEventArgs^ e) override
        {
            Form::OnMouseMove(e);
            if (dragging)
            {
                this->Location = Point(this->Left + e->X - dragFrom.X, this->Top + e->Y - dragFrom.Y);
                return;
            }
            bool h = closeRect.Contains(e->Location);
            if (h != hoverClose) { hoverClose = h; Invalidate(closeRect); }
            this->Cursor = h ? Cursors::Hand : Cursors::Default;
        }

        virtual void OnMouseUp(MouseEventArgs^ e) override
        {
            Form::OnMouseUp(e);
            dragging = false;
        }

        virtual void OnMouseLeave(EventArgs^ e) override
        {
            Form::OnMouseLeave(e);
            if (hoverClose) { hoverClose = false; Invalidate(closeRect); }
        }

    private:
        System::Drawing::Font^ titleFont;
        System::Drawing::Font^ subFont;
        Rectangle closeRect;
        bool hoverClose;
        bool dragging;
        Point dragFrom;
        int nextRight;

        void OnFooterPaint(Object^ sender, PaintEventArgs^ e)
        {
            Pen^ p = gcnew Pen(UiTheme::Argb(240, 235, 224));
            e->Graphics->DrawLine(p, 0, 0, footer->Width, 0);
            delete p;
        }
    };

    // ------------------------------------------------------------------
    //  6 kutulu kod girisi
    // ------------------------------------------------------------------
    public ref class CodeBox : public Control
    {
    public:
        event EventHandler^ Completed;

        CodeBox()
        {
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::Selectable | ControlStyles::ResizeRedraw, true);
            this->TabStop = true;
            this->Size = System::Drawing::Size(6 * 52 + 5 * 10, 62);
            this->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 20.0f);
            this->Cursor = Cursors::IBeam;
            this->BackColor = Color::White;
            digits = String::Empty;
        }

        property String^ Code { String^ get() { return digits; } }

        property bool Error
        {
            bool get() { return error; }
            void set(bool v) { error = v; Invalidate(); }
        }

        void Clear() { digits = String::Empty; error = false; Invalidate(); }

    protected:
        virtual void OnMouseDown(MouseEventArgs^ e) override { Control::OnMouseDown(e); Focus(); }
        virtual void OnGotFocus(EventArgs^ e) override { Control::OnGotFocus(e); Invalidate(); }
        virtual void OnLostFocus(EventArgs^ e) override { Control::OnLostFocus(e); Invalidate(); }

        virtual void OnKeyPress(KeyPressEventArgs^ e) override
        {
            wchar_t ch = e->KeyChar;
            if (ch >= L'0' && ch <= L'9')
            {
                if (error) { digits = String::Empty; error = false; }
                if (digits->Length < 6)
                {
                    digits = String::Concat(digits, gcnew String(ch, 1));
                    Invalidate();
                    if (digits->Length == 6) Completed(this, EventArgs::Empty);
                }
                e->Handled = true;
            }
            else if (ch == L'\b')
            {
                if (error) { digits = String::Empty; error = false; }
                else if (digits->Length > 0) digits = digits->Substring(0, digits->Length - 1);
                Invalidate();
                e->Handled = true;
            }
            Control::OnKeyPress(e);
        }

        virtual void OnKeyDown(KeyEventArgs^ e) override
        {
            Control::OnKeyDown(e);
            if (e->Control && e->KeyCode == Keys::V)
            {
                String^ t = nullptr;
                try { t = Clipboard::GetText(); }
                catch (Exception^) { t = nullptr; }
                if (t == nullptr) return;
                System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
                for (int i = 0; i < t->Length && sb->Length < 6; i++)
                    if (t[i] >= L'0' && t[i] <= L'9') sb->Append(t[i]);
                digits = sb->ToString();
                error = false;
                Invalidate();
                e->Handled = true;
                if (digits->Length == 6) Completed(this, EventArgs::Empty);
            }
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->Clear(BackColor);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Color acc = UiStyle::Accent();
            for (int i = 0; i < 6; i++)
            {
                RectangleF r = RectangleF(i * 62.0f + 1.0f, 1.0f, 50.0f, Height - 2.0f);
                bool filled = i < digits->Length;
                bool current = Focused && i == digits->Length;
                Color fill = error ? UiTheme::Argb(253, 236, 232) : (filled ? UiStyle::Mix(acc, Color::White, 0.9f) : UiStyle::FieldFill());
                Color border = error ? UiStyle::Coral() : (current ? acc : (filled ? UiStyle::Mix(acc, Color::White, 0.5f) : UiStyle::Line()));
                UiStyle::FillRound(g, fill, r, 12.0f);
                UiStyle::DrawRound(g, border, current || error ? 2.0f : 1.2f, r, 12.0f);
                if (filled)
                {
                    TextRenderer::DrawText(g, digits->Substring(i, 1), Font,
                        Rectangle((int)r.X, (int)r.Y, (int)r.Width, (int)r.Height),
                        error ? UiStyle::Coral() : UiStyle::Navy(),
                        TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine);
                }
                else if (current)
                {
                    Pen^ caret = gcnew Pen(acc, 2.0f);
                    float cx = r.X + r.Width / 2.0f;
                    g->DrawLine(caret, cx, r.Y + 17.0f, cx, r.Bottom - 17.0f);
                    delete caret;
                }
            }
        }

    private:
        String^ digits;
        bool error;
    };

    // ------------------------------------------------------------------
    //  Dogrulama kodu penceresi (demo: kod "gelen kutusu" kartinda gorunur)
    // ------------------------------------------------------------------
    public ref class CodeDialog : public ModernDialog
    {
    public:
        CodeDialog(String^ email, String^ title)
            : ModernDialog(title, L"E-postana gelen 6 haneli kodu gir", (wchar_t)0xE715, UiStyle::Accent(), 460, 250)
        {
            this->email = email;
            attempts = 3;
            int y = BodyTop;
            AddText(String::Format(L"Kodu {0} adresine g\u00f6nderdik.", email), 28, y, 404, 22, 9.5f, false, UiStyle::Gray());
            cardRect = Rectangle(28, y + 30, 404, 66);

            box = gcnew CodeBox();
            box->Location = Point((ClientSize.Width - box->Width) / 2, y + 112);
            box->Completed += gcnew EventHandler(this, &CodeDialog::OnCompleted);
            Controls->Add(box);

            status = AddText(L"3 deneme hakk\u0131n var.", 28, y + 184, 404, 22, 9.5f, false, UiStyle::Gray());
            status->TextAlign = ContentAlignment::MiddleCenter;

            resend = gcnew LinkLabel();
            resend->AutoSize = false;
            resend->Location = Point(28, y + 208);
            resend->Size = System::Drawing::Size(404, 22);
            resend->TextAlign = ContentAlignment::MiddleCenter;
            resend->BackColor = Color::White;
            resend->LinkColor = UiStyle::AccentText();
            resend->ActiveLinkColor = UiStyle::Accent();
            resend->LinkBehavior = System::Windows::Forms::LinkBehavior::HoverUnderline;
            resend->Font = gcnew System::Drawing::Font(L"Segoe UI Semibold", 9.5f);
            resend->LinkClicked += gcnew LinkLabelLinkClickedEventHandler(this, &CodeDialog::OnResend);
            Controls->Add(resend);

            PillButton^ ok = AddButton(L"Onayla", true, System::Windows::Forms::DialogResult::None);
            ok->Click += gcnew EventHandler(this, &CodeDialog::OnConfirm);
            PillButton^ cancel = AddButton(L"Vazge\u00e7", false, System::Windows::Forms::DialogResult::Cancel);
            this->AcceptButton = ok;
            this->CancelButton = cancel;

            shake = gcnew System::Windows::Forms::Timer();
            shake->Interval = 28;
            shake->Tick += gcnew EventHandler(this, &CodeDialog::OnShake);
            cooldown = gcnew System::Windows::Forms::Timer();
            cooldown->Interval = 1000;
            cooldown->Tick += gcnew EventHandler(this, &CodeDialog::OnCooldown);

            NewCode();
            StartCooldown();
        }

        property bool Failed { bool get() { return failed; } }

    protected:
        virtual void OnShown(EventArgs^ e) override
        {
            ModernDialog::OnShown(e);
            box->Focus();
        }

        virtual void OnFormClosed(FormClosedEventArgs^ e) override
        {
            shake->Stop();
            cooldown->Stop();
            ModernDialog::OnFormClosed(e);
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            ModernDialog::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Color acc = UiStyle::Accent();
            RectangleF r = RectangleF((float)cardRect.X, (float)cardRect.Y, (float)cardRect.Width, (float)cardRect.Height);
            UiStyle::FillRound(g, UiStyle::Mix(acc, Color::White, 0.9f), r, 14.0f);
            UiStyle::DrawRound(g, UiStyle::Mix(acc, Color::White, 0.7f), 1.0f, r, 14.0f);
            SolidBrush^ wb = gcnew SolidBrush(Color::White);
            g->FillEllipse(wb, cardRect.X + 14, cardRect.Y + 13, 40, 40);
            delete wb;
            UiStyle::DrawIcon(g, (wchar_t)0xE715, L"@", RectangleF(cardRect.X + 14.0f, cardRect.Y + 13.0f, 40.0f, 40.0f), acc, 13.0f);
            System::Drawing::Font^ smallFont = gcnew System::Drawing::Font(L"Segoe UI Semibold", 8.5f);
            System::Drawing::Font^ bigFont = gcnew System::Drawing::Font(L"Segoe UI Semibold", 13.0f);
            TextRenderer::DrawText(g, L"DEMO GELEN KUTUSU", smallFont, Rectangle(cardRect.X + 66, cardRect.Y + 10, 300, 18),
                UiStyle::AccentText(), TextFormatFlags::Left | TextFormatFlags::SingleLine);
            TextRenderer::DrawText(g, L"Kamp\u00fcs A\u011f\u0131 kodun:  " + code->Substring(0, 3) + L" " + code->Substring(3), bigFont,
                Rectangle(cardRect.X + 66, cardRect.Y + 28, 320, 28), UiStyle::Navy(), TextFormatFlags::Left | TextFormatFlags::SingleLine);
            delete smallFont;
            delete bigFont;
        }

    private:
        String^ email;
        String^ code;
        int attempts;
        bool failed;
        Rectangle cardRect;
        CodeBox^ box;
        Label^ status;
        LinkLabel^ resend;
        System::Windows::Forms::Timer^ shake;
        System::Windows::Forms::Timer^ cooldown;
        int shakeStep;
        int boxLeft;
        int waitSec;

        void NewCode()
        {
            cli::array<System::Byte>^ b = gcnew cli::array<System::Byte>(4);
            System::Security::Cryptography::RandomNumberGenerator::Create()->GetBytes(b);
            int v = Math::Abs(BitConverter::ToInt32(b, 0) % 900000) + 100000;
            code = Convert::ToString(v);
        }

        void SetStatus(String^ text, bool bad)
        {
            status->Text = text;
            status->ForeColor = bad ? UiStyle::Coral() : UiStyle::Gray();
        }

        void StartCooldown()
        {
            waitSec = 30;
            resend->Enabled = false;
            resend->Text = String::Format(L"Kodu yeniden g\u00f6nder ({0} sn)", waitSec);
            cooldown->Start();
        }

        void OnCooldown(Object^ sender, EventArgs^ e)
        {
            waitSec--;
            if (waitSec <= 0)
            {
                cooldown->Stop();
                resend->Enabled = true;
                resend->Text = L"Kodu yeniden g\u00f6nder";
            }
            else resend->Text = String::Format(L"Kodu yeniden g\u00f6nder ({0} sn)", waitSec);
        }

        void OnResend(Object^ sender, LinkLabelLinkClickedEventArgs^ e)
        {
            NewCode();
            attempts = 3;
            box->Clear();
            SetStatus(L"Yeni kod g\u00f6nderildi. 3 deneme hakk\u0131n var.", false);
            Invalidate(cardRect);
            StartCooldown();
            box->Focus();
        }

        void OnCompleted(Object^ sender, EventArgs^ e) { Check(); }
        void OnConfirm(Object^ sender, EventArgs^ e) { Check(); }

        void Check()
        {
            if (box->Code->Length < 6)
            {
                SetStatus(L"Kodun 6 hanesini de yaz.", true);
                box->Focus();
                return;
            }
            if (String::Equals(box->Code, code))
            {
                this->DialogResult = System::Windows::Forms::DialogResult::OK;
                return;
            }
            attempts--;
            if (attempts <= 0)
            {
                failed = true;
                this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
                return;
            }
            box->Error = true;
            SetStatus(String::Format(L"Kod yanl\u0131\u015f. {0} deneme hakk\u0131n kald\u0131.", attempts), true);
            boxLeft = (ClientSize.Width - box->Width) / 2;
            shakeStep = 0;
            shake->Start();
            box->Focus();
        }

        void OnShake(Object^ sender, EventArgs^ e)
        {
            cli::array<int>^ dx = gcnew cli::array<int> { -10, 9, -7, 6, -4, 3, -1, 0 };
            if (shakeStep >= dx->Length) { shake->Stop(); box->Left = boxLeft; return; }
            box->Left = boxLeft + dx[shakeStep];
            shakeStep++;
        }
    };

    // ------------------------------------------------------------------
    //  Aramali renkli secim listesi (bolum / fakulte)
    // ------------------------------------------------------------------
    public ref class PickDialog : public ModernDialog
    {
    public:
        PickDialog(String^ title, String^ subtitle, String^ prompt, cli::array<String^>^ items)
            : ModernDialog(title, subtitle, (wchar_t)0xE7BE, UiStyle::Accent(), 480, 392)
        {
            all = items;
            rows = gcnew List<String^>();
            hover = -1;
            int y = BodyTop;
            int w = ClientSize.Width - 56;
            AddText(prompt, 28, y, w, 22, 9.5f, false, UiStyle::Gray());

            search = gcnew FieldBox(w, (wchar_t)0xE721, false);
            search->Location = Point(28, y + 28);
            search->Box->TextChanged += gcnew EventHandler(this, &PickDialog::OnSearch);
            search->Box->KeyDown += gcnew KeyEventHandler(this, &PickDialog::OnSearchKey);
            Controls->Add(search);

            list = gcnew ListBox();
            list->BorderStyle = System::Windows::Forms::BorderStyle::None;
            list->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
            list->ItemHeight = 46;
            list->IntegralHeight = false;
            list->Location = Point(28, y + 84);
            list->Size = System::Drawing::Size(w, 270);
            list->BackColor = Color::White;
            list->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.5f);
            list->DrawItem += gcnew DrawItemEventHandler(this, &PickDialog::OnDrawItem);
            list->MouseMove += gcnew MouseEventHandler(this, &PickDialog::OnListMove);
            list->MouseLeave += gcnew EventHandler(this, &PickDialog::OnListLeave);
            list->DoubleClick += gcnew EventHandler(this, &PickDialog::OnListDouble);
            list->SelectedIndexChanged += gcnew EventHandler(this, &PickDialog::OnListSelect);
            Controls->Add(list);

            status = AddText(L"", 28, y + 360, w, 22, 9.5f, false, UiStyle::Coral());

            PillButton^ ok = AddButton(L"Devam", true, System::Windows::Forms::DialogResult::None);
            ok->Click += gcnew EventHandler(this, &PickDialog::OnConfirm);
            PillButton^ cancel = AddButton(L"Vazge\u00e7", false, System::Windows::Forms::DialogResult::Cancel);
            this->AcceptButton = ok;
            this->CancelButton = cancel;
            Fill();
        }

        property String^ Result { String^ get() { return result; } }

    protected:
        virtual void OnShown(EventArgs^ e) override
        {
            ModernDialog::OnShown(e);
            UiStyle::Cue(search->Box, L"Ara ya da b\u00f6l\u00fcm\u00fcn\u00fc yaz\u2026");
            search->Box->Focus();
        }

    private:
        cli::array<String^>^ all;
        List<String^>^ rows;
        bool custom;
        int hover;
        String^ result;
        FieldBox^ search;
        ListBox^ list;
        Label^ status;

        void Fill()
        {
            String^ q = search->Box->Text->Trim();
            String^ fq = UiStyle::Fold(q);
            rows->Clear();
            bool exact = false;
            for each (String^ s in all)
            {
                String^ fs = UiStyle::Fold(s);
                if (fq->Length == 0 || fs->Contains(fq)) rows->Add(s);
                if (fq->Length > 0 && String::Equals(fs, fq)) exact = true;
            }
            custom = q->Length >= 3 && !exact;
            if (custom) rows->Insert(0, q);
            list->BeginUpdate();
            list->Items->Clear();
            for each (String^ s in rows) list->Items->Add(s);
            list->EndUpdate();
            hover = -1;
            if (custom && rows->Count == 1) list->SelectedIndex = 0;
        }

        static String^ InitialsOf(String^ s)
        {
            cli::array<String^>^ words = s->Split(gcnew cli::array<wchar_t> { L' ', L'-', L',' }, StringSplitOptions::RemoveEmptyEntries);
            System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
            for each (String^ w in words)
            {
                String^ f = UiStyle::Fold(w);
                if (String::Equals(f, L"ve") || f->StartsWith(L"fakulte") || f->StartsWith(L"bolum")) continue;
                sb->Append(Char::ToUpper(w[0], gcnew System::Globalization::CultureInfo(L"tr-TR")));
                if (sb->Length == 2) break;
            }
            if (sb->Length == 0) return L"?";
            return sb->ToString();
        }

        static Color ToneOf(String^ s)
        {
            cli::array<int>^ hex = gcnew cli::array<int> { 0x0D766C, 0x6C5CC4, 0x2563EB, 0xE2553E, 0x16884A, 0xD96A12, 0xD63384, 0x1E3A8A };
            int h = 0;
            for (int i = 0; i < s->Length; i++) h = (h * 31 + (int)s[i]) & 0x7FFFFFFF;
            int v = hex[h % hex->Length];
            return UiTheme::Map(Color::FromArgb((v >> 16) & 255, (v >> 8) & 255, v & 255));
        }

        void OnDrawItem(Object^ sender, DrawItemEventArgs^ e)
        {
            if (e->Index < 0 || e->Index >= rows->Count) return;
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Rectangle b = e->Bounds;
            g->FillRectangle(Brushes::White, b);
            bool sel = (e->State & DrawItemState::Selected) == DrawItemState::Selected;
            bool isCustom = custom && e->Index == 0;
            String^ s = rows[e->Index];
            Color acc = UiStyle::Accent();
            RectangleF card = RectangleF(b.X + 1.0f, b.Y + 3.0f, b.Width - 4.0f, b.Height - 6.0f);
            if (sel) UiStyle::FillRound(g, UiStyle::Mix(acc, Color::White, 0.86f), card, 12.0f);
            else if (e->Index == hover) UiStyle::FillRound(g, UiTheme::Argb(246, 245, 251), card, 12.0f);

            Color tone = isCustom ? acc : ToneOf(s);
            RectangleF circ = RectangleF(card.X + 8.0f, card.Y + (card.Height - 30.0f) / 2.0f, 30.0f, 30.0f);
            SolidBrush^ cb = gcnew SolidBrush(UiStyle::Mix(tone, Color::White, isCustom ? 0.0f : 0.8f));
            g->FillEllipse(cb, circ);
            delete cb;
            if (isCustom)
                UiStyle::DrawIcon(g, (wchar_t)0xE710, L"+", circ, Color::White, 11.0f);
            else
            {
                System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Segoe UI Semibold", 8.5f);
                TextRenderer::DrawText(g, InitialsOf(s), f, Rectangle((int)circ.X, (int)circ.Y, (int)circ.Width, (int)circ.Height), tone,
                    TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine);
                delete f;
            }

            String^ text = isCustom ? String::Format(L"\u201c{0}\u201d olarak ekle", s) : s;
            Rectangle tr = Rectangle((int)circ.Right + 12, (int)card.Y, (int)card.Width - 96, (int)card.Height);
            TextRenderer::DrawText(g, text, list->Font, tr, sel ? UiStyle::AccentText() : UiStyle::Navy(),
                TextFormatFlags::Left | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine | TextFormatFlags::EndEllipsis);
            if (sel)
                UiStyle::DrawIcon(g, (wchar_t)0xE73E, L"v", RectangleF(card.Right - 38.0f, card.Y, 30.0f, card.Height), acc, 12.0f);
        }

        void OnListMove(Object^ sender, MouseEventArgs^ e)
        {
            int i = list->IndexFromPoint(e->Location);
            if (i != hover) { hover = i; list->Invalidate(); }
            list->Cursor = (i >= 0) ? Cursors::Hand : Cursors::Default;
        }

        void OnListLeave(Object^ sender, EventArgs^ e) { if (hover != -1) { hover = -1; list->Invalidate(); } }
        void OnListSelect(Object^ sender, EventArgs^ e) { status->Text = L""; list->Invalidate(); }
        void OnListDouble(Object^ sender, EventArgs^ e) { if (list->SelectedIndex >= 0) Accept(); }
        void OnSearch(Object^ sender, EventArgs^ e) { status->Text = L""; Fill(); }

        void OnSearchKey(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Down && list->Items->Count > 0)
            {
                list->Focus();
                if (list->SelectedIndex < 0) list->SelectedIndex = 0;
                e->Handled = true;
            }
        }

        void OnConfirm(Object^ sender, EventArgs^ e) { Accept(); }

        void Accept()
        {
            String^ pick = nullptr;
            int i = list->SelectedIndex;
            if (i >= 0 && i < rows->Count) pick = rows[i];
            else if (rows->Count == 1) pick = rows[0];
            else if (search->Box->Text->Trim()->Length >= 3) pick = search->Box->Text->Trim();
            if (pick == nullptr)
            {
                status->Text = L"Listeden bir b\u00f6l\u00fcm se\u00e7 ya da ad\u0131n\u0131 yaz.";
                search->Error = true;
                search->Box->Focus();
                return;
            }
            result = pick->Replace(L";", L",")->Trim();
            this->DialogResult = System::Windows::Forms::DialogResult::OK;
        }
    };

    // ------------------------------------------------------------------
    //  Tek kutulu soru penceresi (sifremi unuttum 1. adim)
    // ------------------------------------------------------------------
    public ref class TextDialog : public ModernDialog
    {
    public:
        TextDialog(String^ title, String^ subtitle, String^ prompt, String^ value, wchar_t glyph, wchar_t fieldGlyph, String^ okText)
            : ModernDialog(title, subtitle, glyph, UiStyle::Accent(), 440, 120)
        {
            int y = BodyTop;
            int w = ClientSize.Width - 56;
            AddText(prompt, 28, y, w, 22, 9.5f, true, UiStyle::Navy());
            field = gcnew FieldBox(w, fieldGlyph, false);
            field->Location = Point(28, y + 28);
            field->Box->Text = value == nullptr ? String::Empty : value;
            Controls->Add(field);
            error = AddText(L"", 28, y + 82, w, 36, 9.5f, false, UiStyle::Coral());
            PillButton^ ok = AddButton(okText, true, System::Windows::Forms::DialogResult::OK);
            PillButton^ cancel = AddButton(L"Vazge\u00e7", false, System::Windows::Forms::DialogResult::Cancel);
            this->AcceptButton = ok;
            this->CancelButton = cancel;
        }

        property String^ Value { String^ get() { return field->Box->Text->Trim(); } }

        property String^ ErrorText
        {
            String^ get() { return error->Text; }
            void set(String^ v) { error->Text = v == nullptr ? String::Empty : v; field->Error = !String::IsNullOrEmpty(v); }
        }

    protected:
        virtual void OnShown(EventArgs^ e) override
        {
            ModernDialog::OnShown(e);
            field->Box->Focus();
            field->Box->SelectAll();
        }

    private:
        FieldBox^ field;
        Label^ error;
    };

    // ------------------------------------------------------------------
    //  Yeni sifre penceresi: iki kutu, goz, guc cubugu
    // ------------------------------------------------------------------
    public ref class PasswordDialog : public ModernDialog
    {
    public:
        PasswordDialog(String^ title, String^ subtitle)
            : ModernDialog(title, subtitle, (wchar_t)0xE72E, UiStyle::Accent(), 440, 280)
        {
            int y = BodyTop;
            int w = ClientSize.Width - 56;
            AddText(L"Yeni \u015fifre", 28, y, w, 22, 9.5f, true, UiStyle::Navy());
            first = gcnew FieldBox(w, (wchar_t)0xE72E, true);
            first->Location = Point(28, y + 26);
            first->Box->TextChanged += gcnew EventHandler(this, &PasswordDialog::OnTyped);
            Controls->Add(first);
            AddText(L"Yeni \u015fifre (tekrar)", 28, y + 82, w, 22, 9.5f, true, UiStyle::Navy());
            second = gcnew FieldBox(w, (wchar_t)0xE72E, true);
            second->Location = Point(28, y + 108);
            second->Box->TextChanged += gcnew EventHandler(this, &PasswordDialog::OnTyped);
            Controls->Add(second);
            barRect = Rectangle(28, y + 168, w, 8);
            meter = AddText(L"", 28, y + 182, w, 20, 9.0f, true, UiStyle::Gray());
            AddText(L"En az 8 karakter, harf ve rakam. \u0130M\u00dc'deki gibi T.C. kimlik numaras\u0131 da olur.", 28, y + 204, w, 38, 9.0f, false, UiStyle::Gray());
            error = AddText(L"", 28, y + 244, w, 22, 9.5f, false, UiStyle::Coral());
            PillButton^ ok = AddButton(L"\u015eifreyi kaydet", true, System::Windows::Forms::DialogResult::OK);
            PillButton^ cancel = AddButton(L"Vazge\u00e7", false, System::Windows::Forms::DialogResult::Cancel);
            this->AcceptButton = ok;
            this->CancelButton = cancel;
        }

        property String^ Password { String^ get() { return first->Box->Text; } }
        property String^ Confirm { String^ get() { return second->Box->Text; } }

        property String^ ErrorText
        {
            String^ get() { return error->Text; }
            void set(String^ v)
            {
                error->Text = v == nullptr ? String::Empty : v;
                first->Error = !String::IsNullOrEmpty(v);
            }
        }

    protected:
        virtual void OnShown(EventArgs^ e) override
        {
            ModernDialog::OnShown(e);
            first->Box->Focus();
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            ModernDialog::OnPaint(e);
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            int seg = (barRect.Width - 16) / 3;
            int s = Strength();
            cli::array<Color>^ cols = gcnew cli::array<Color> { UiStyle::Coral(), UiTheme::Argb(217, 106, 18), UiTheme::Argb(22, 136, 74) };
            for (int i = 0; i < 3; i++)
            {
                Color c = (i < s) ? cols[s - 1] : UiTheme::Argb(232, 230, 240);
                UiStyle::FillRound(g, c, RectangleF((float)(barRect.X + i * (seg + 8)), (float)barRect.Y, (float)seg, (float)barRect.Height), 4.0f);
            }
        }

    private:
        FieldBox^ first;
        FieldBox^ second;
        Label^ meter;
        Label^ error;
        Rectangle barRect;

        int Strength()
        {
            String^ p = first->Box->Text;
            if (p->Length == 0) return 0;
            bool letter = false, digit = false, other = false;
            for (int i = 0; i < p->Length; i++)
            {
                if (Char::IsLetter(p[i])) letter = true;
                else if (Char::IsDigit(p[i])) digit = true;
                else other = true;
            }
            if (p->Length < 8 || !letter) return 1;
            if (digit && (other || p->Length >= 12)) return 3;
            return 2;
        }

        void OnTyped(Object^ sender, EventArgs^ e)
        {
            int s = Strength();
            cli::array<String^>^ names = gcnew cli::array<String^> { L"", L"Zay\u0131f", L"Orta", L"G\u00fc\u00e7l\u00fc" };
            String^ t = names[s];
            if (s == 1 && first->Box->Text->Length > 0)
            {
                bool digitsOnly = true;
                for (int i = 0; i < first->Box->Text->Length; i++)
                    if (!Char::IsDigit(first->Box->Text[i])) digitsOnly = false;
                if (digitsOnly) t = L"Zay\u0131f \u00b7 yaln\u0131zca rakam, tahmin edilebilir";
            }
            if (first->Box->Text->Length > 0 && second->Box->Text->Length > 0)
            {
                if (String::Equals(first->Box->Text, second->Box->Text)) t = t + L"  \u00b7  \u015eifreler ayn\u0131";
                else t = t + L"  \u00b7  \u015eifreler farkl\u0131";
            }
            meter->Text = t;
            error->Text = L"";
            Invalidate(barRect);
        }
    };

    // ------------------------------------------------------------------
    //  Kisa yollar
    // ------------------------------------------------------------------
    public ref class UiDialogs abstract sealed
    {
    public:
        // kind: 0 bilgi, 1 basari, 2 uyari, 3 hata
        static System::Windows::Forms::DialogResult Show(System::Windows::Forms::IWin32Window^ owner, String^ title, String^ text, int kind)
        {
            Color tone = UiStyle::Accent();
            wchar_t glyph = (wchar_t)0xE946;
            String^ sub = L"Bilgi";
            if (kind == 1) { tone = UiTheme::Argb(22, 136, 74); glyph = (wchar_t)0xE930; sub = L"Tamamland\u0131"; }
            else if (kind == 2) { tone = UiTheme::Argb(217, 106, 18); glyph = (wchar_t)0xE7BA; sub = L"Dikkat"; }
            else if (kind == 3) { tone = UiStyle::Coral(); glyph = (wchar_t)0xE783; sub = L"Bir sorun var"; }
            int W = 440;
            System::Drawing::Font^ bf = gcnew System::Drawing::Font(L"Segoe UI", 10.5f);
            System::Drawing::Size sz = TextRenderer::MeasureText(text, bf, System::Drawing::Size(W - 64, 4000), TextFormatFlags::WordBreak);
            int bodyH = Math::Max(44, sz.Height + 26);
            ModernDialog^ d = gcnew ModernDialog(title, sub, glyph, tone, W, bodyH);
            Label^ l = gcnew Label();
            l->AutoSize = false;
            l->Font = bf;
            l->Text = text;
            l->ForeColor = UiStyle::Navy();
            l->BackColor = Color::White;
            l->Location = Point(32, d->BodyTop - 4);
            l->Size = System::Drawing::Size(W - 64, sz.Height + 8);
            d->Controls->Add(l);
            PillButton^ ok = d->AddButton(L"Tamam", true, System::Windows::Forms::DialogResult::OK);
            d->AcceptButton = ok;
            d->CancelButton = ok;
            System::Windows::Forms::DialogResult r = d->ShowDialog(owner);
            delete d;
            return r;
        }

        // Kod olusturur, "gonderir" (demo: pencerede gosterir), dogrulanirsa true
        static bool VerifyCode(System::Windows::Forms::IWin32Window^ owner, String^ email, String^ title)
        {
            CodeDialog^ d = gcnew CodeDialog(email, title);
            bool ok = d->ShowDialog(owner) == System::Windows::Forms::DialogResult::OK;
            bool failed = d->Failed;
            delete d;
            if (!ok && failed)
                Show(owner, title, L"Kod 3 kez yanl\u0131\u015f girildi. G\u00fcvenli\u011fin i\u00e7in i\u015flem iptal edildi; yeniden deneyebilirsin.", 3);
            return ok;
        }
    };

    // ------------------------------------------------------------------
    //  Menu cizimi: beyaz, yuvarlak secim, anahtar (toggle), tik
    // ------------------------------------------------------------------
    public ref class ModernMenuRenderer : public ToolStripProfessionalRenderer
    {
    public:
        ModernMenuRenderer() : ToolStripProfessionalRenderer()
        {
            this->RoundedEdges = false;
        }

    protected:
        virtual void OnRenderToolStripBackground(ToolStripRenderEventArgs^ e) override
        {
            e->Graphics->Clear(Color::White);
        }

        virtual void OnRenderToolStripBorder(ToolStripRenderEventArgs^ e) override
        {
            if (UiStyle::DwmRounded()) return;
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            UiStyle::DrawRound(g, UiStyle::Line(), 1.0f,
                RectangleF(0.5f, 0.5f, e->ToolStrip->Width - 1.0f, e->ToolStrip->Height - 1.0f), 12.0f);
        }

        virtual void OnRenderImageMargin(ToolStripRenderEventArgs^ e) override { }

        // Varsayilan tik kutusu cizilmez; sagda anahtar ya da tik cizilir (ikon ayrica cizilir)
        virtual void OnRenderItemCheck(ToolStripItemImageRenderEventArgs^ e) override { }

        virtual void OnRenderMenuItemBackground(ToolStripItemRenderEventArgs^ e) override
        {
            ToolStripItem^ it = e->Item;
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            if ((it->Selected || it->Pressed) && it->Enabled)
                UiStyle::FillRound(g, UiStyle::AccentTint(0.88f), RectangleF(4.0f, 1.0f, it->Width - 8.0f, it->Height - 2.0f), 9.0f);
            ToolStripMenuItem^ mi = dynamic_cast<ToolStripMenuItem^>(it);
            if (mi == nullptr || mi->HasDropDownItems) return;
            if (mi->CheckOnClick)
                UiStyle::DrawToggle(g, Rectangle(it->Width - 54, (it->Height - 20) / 2, 36, 20), mi->Checked);
            else if (mi->Checked)
                UiStyle::DrawIcon(g, (wchar_t)0xE73E, L"v", RectangleF(it->Width - 46.0f, 0.0f, 28.0f, (float)it->Height), UiStyle::Accent(), 11.0f);
        }

        virtual void OnRenderItemText(ToolStripItemTextRenderEventArgs^ e) override
        {
            ToolStripItem^ it = e->Item;
            if (!it->Enabled) e->TextColor = UiTheme::Argb(160, 164, 178);
            else if (it->ForeColor.ToArgb() == UiStyle::Navy().ToArgb())
            {
                if (it->Selected || it->Pressed) e->TextColor = UiStyle::AccentText();
                else e->TextColor = UiStyle::Navy();
            }
            else e->TextColor = it->ForeColor;
            ToolStripProfessionalRenderer::OnRenderItemText(e);
        }

        virtual void OnRenderSeparator(ToolStripSeparatorRenderEventArgs^ e) override
        {
            int y = e->Item->Height / 2;
            Pen^ p = gcnew Pen(UiTheme::Argb(236, 234, 244));
            e->Graphics->DrawLine(p, 14, y, e->Item->Width - 14, y);
            delete p;
        }

        virtual void OnRenderArrow(ToolStripArrowRenderEventArgs^ e) override
        {
            e->ArrowColor = (e->Item != nullptr && e->Item->Selected) ? UiStyle::AccentText() : UiTheme::Argb(140, 146, 165);
            ToolStripProfessionalRenderer::OnRenderArrow(e);
        }

    public:
        // Menuyu modern gorunume getirir (alt menuler dahil). Ogeler eklendikten sonra cagrilir.
        static void Apply(ToolStripDropDown^ m)
        {
            if (m == nullptr) return;
            m->Renderer = gcnew ModernMenuRenderer();
            m->Padding = System::Windows::Forms::Padding(4, 8, 4, 8);
            m->BackColor = Color::White;
            m->ForeColor = UiStyle::Navy();
            m->HandleCreated += gcnew EventHandler(&UiStyle::OnRoundWindowEvent);
            m->Opened += gcnew EventHandler(&UiStyle::OnRoundWindowEvent);
            ToolStripDropDownMenu^ dm = dynamic_cast<ToolStripDropDownMenu^>(m);
            if (dm != nullptr)
            {
                dm->ShowCheckMargin = false;
                dm->ShowImageMargin = true;
                dm->ImageScalingSize = System::Drawing::Size(26, 26);
            }
            for each (ToolStripItem^ x in m->Items)
            {
                ToolStripMenuItem^ mi = dynamic_cast<ToolStripMenuItem^>(x);
                if (mi == nullptr) continue;
                mi->Padding = System::Windows::Forms::Padding(4, 6, 4, 6);
                mi->ImageScaling = ToolStripItemImageScaling::None;
                // sagdaki anahtar / tik icin yer ayir
                if (!mi->HasDropDownItems && String::IsNullOrEmpty(mi->ShortcutKeyDisplayString))
                    mi->ShortcutKeyDisplayString = L"\u2003\u2003\u2003";
                if (mi->HasDropDownItems) Apply(mi->DropDown);
            }
        }
    };
}
