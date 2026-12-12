#pragma once
// =====================================================================
//  UiSkin.h  -  Kampus Agi yumusak gorunum katmani
//
//  Tasarim ekranindaki (Designer) kontroller hic degistirilmeden, program
//  acilirken su yenilikler uygulanir:
//   - Renkler : tasarimdaki canli renkler oldugu gibi kalir (UiTheme.h)
//   - Dugmeler: puruzsuz yuvarlak kose, imlec gelince yavasca renk degisimi
//   - Onay kutulari: yuvarlak, tema renginde tikli kutu
//   - Metin kutulari: yuvarlak cerceve, odakta tema renginde kenar
//   - Acilir listeler (ComboBox, tarih, sayi): eski oklar yerine tek asagi
//     ok; tiklayinca yuvarlak, aramali secenek listesi acilir (DropField)
//   - Yuvarlak paneller: kenarlari yumusatilir (tirtik gorunmez)
//   - Tiklanabilir her seyde el isareti
//   - Sayfa gecisleri: yumusak (yavas) solma efekti (BeginFade / EndFade)
//   - (i) bilgi noktasi: ustune gelince aciklama gosterir (AddInfo)
// =====================================================================

#include "UiTheme.h"
#include "UiDialogs.h"
#include "UiFx.h"

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    // Bir kontrolun imlec / basili durumu (renk gecisi icin)
    // ------------------------------------------------------------------
    //  Pencere sirasi (z-order) yardimcisi
    //  Gizli sekmelerdeki kontroller sonradan olusunca yeni pencere en uste
    //  cikabiliyor; bu yardimci dogru sirayi Windows'a tekrar soyler.
    // ------------------------------------------------------------------
    public ref class SkinNative abstract sealed
    {
    public:
        [System::Runtime::InteropServices::DllImport("user32.dll")]
        static int SetWindowPos(System::IntPtr hWnd, System::IntPtr hWndInsertAfter, int x, int y, int cx, int cy, unsigned int flags);

        // a, b'nin hemen onunde (ustunde) dursun
        static void KeepAbove(Control^ a, Control^ b)
        {
            if (a == nullptr || b == nullptr || !a->IsHandleCreated || !b->IsHandleCreated) return;
            if (!Object::ReferenceEquals(a->Parent, b->Parent)) return;
            SetWindowPos(b->Handle, a->Handle, 0, 0, 0, 0, 0x0001u | 0x0002u | 0x0010u);   // NOSIZE | NOMOVE | NOACTIVATE
        }
    };

    public ref class SkinState
    {
    public:
        float hover;
        float target;
        bool down;
    };

    // ------------------------------------------------------------------
    //  Secenek listesi (acilir listenin icinde): yuvarlak satirlar
    // ------------------------------------------------------------------
    public ref class PickList : public ListBox
    {
    public:
        int Current;      // su an secili olanin liste sirasi (-1: yok)

        PickList()
        {
            Current = -1;
            hoverIndex = -1;
            this->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
            this->ItemHeight = 32;
            this->BorderStyle = System::Windows::Forms::BorderStyle::None;
            this->IntegralHeight = false;
            this->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.0f);
            this->BackColor = Color::White;
            this->ForeColor = UiTheme::RoseInk();
            this->Cursor = Cursors::Hand;
            UiFx::SetDoubleBuffered(this);
        }

    protected:
        virtual void OnMouseMove(MouseEventArgs^ e) override
        {
            ListBox::OnMouseMove(e);
            int i = IndexFromPoint(e->Location);
            if (i != hoverIndex) { hoverIndex = i; Invalidate(); }
        }

        virtual void OnMouseLeave(EventArgs^ e) override
        {
            ListBox::OnMouseLeave(e);
            hoverIndex = -1;
            Invalidate();
        }

        virtual void OnDrawItem(DrawItemEventArgs^ e) override
        {
            if (e->Index < 0 || e->Index >= Items->Count) return;
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Rectangle r = e->Bounds;
            SolidBrush^ bg = gcnew SolidBrush(Color::White);
            g->FillRectangle(bg, r);
            delete bg;
            bool sel = (e->State & DrawItemState::Selected) == DrawItemState::Selected;
            bool hov = (e->Index == hoverIndex);
            if (sel || hov)
            {
                Color f = sel ? UiStyle::AccentTint(0.84f) : UiStyle::AccentTint(0.92f);
                UiStyle::FillRound(g, f, RectangleF(r.X + 4.0f, r.Y + 2.0f, r.Width - 8.0f, r.Height - 4.0f), 9.0f);
            }
            String^ text = GetItemText(Items[e->Index]);
            bool cur = (e->Index == Current);
            Color tc = cur ? UiStyle::AccentText() : UiTheme::RoseInk();
            TextRenderer::DrawText(g, text, Font, Rectangle(r.X + 14, r.Y, r.Width - 48, r.Height), tc,
                TextFormatFlags::Left | TextFormatFlags::VerticalCenter | TextFormatFlags::EndEllipsis | TextFormatFlags::SingleLine | TextFormatFlags::NoPrefix);
            if (cur)
                UiStyle::DrawIcon(g, (wchar_t)0xE73E, L"v", RectangleF(r.Right - 36.0f, (float)r.Y, 28.0f, (float)r.Height), UiStyle::Accent(), 10.0f);
        }

    private:
        int hoverIndex;
    };

    // ------------------------------------------------------------------
    //  DropField: eski acilir kutunun (ComboBox / DateTimePicker /
    //  NumericUpDown) ustune oturan yuvarlak secim alani.
    //  Asil kutu yerinde kalir; secim yine ona yazilir, boylece programin
    //  geri kalani (SelectedIndexChanged vb.) hic degismeden calisir.
    // ------------------------------------------------------------------
    public ref class DropField : public Control
    {
    public:
        Control^ Source;

        DropField(Control^ src)
        {
            Source = src;
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::ResizeRedraw | ControlStyles::Selectable, true);
            this->Cursor = Cursors::Hand;
            this->TabStop = true;
            this->Font = src->Font;
            this->Bounds = src->Bounds;
            this->Anchor = src->Anchor;
            this->TabIndex = src->TabIndex;
            this->Visible = src->Visible;
            this->Enabled = src->Enabled;
            this->AccessibleName = src->AccessibleName;
            src->TabStop = false;

            Control^ parent = src->Parent;
            int idx = parent->Controls->GetChildIndex(src);
            parent->Controls->Add(this);
            parent->Controls->SetChildIndex(this, idx);   // asil kutunun hemen onunde

            src->VisibleChanged += gcnew EventHandler(this, &DropField::OnSourceVisible);
            src->EnabledChanged += gcnew EventHandler(this, &DropField::OnSourceEnabled);
            src->LocationChanged += gcnew EventHandler(this, &DropField::OnSourceBounds);
            src->SizeChanged += gcnew EventHandler(this, &DropField::OnSourceBounds);
            src->HandleCreated += gcnew EventHandler(this, &DropField::OnSourceHandle);

            ComboBox^ cb = dynamic_cast<ComboBox^>(src);
            DateTimePicker^ dp = dynamic_cast<DateTimePicker^>(src);
            NumericUpDown^ nu = dynamic_cast<NumericUpDown^>(src);
            if (cb != nullptr)
            {
                cb->SelectedIndexChanged += gcnew EventHandler(this, &DropField::OnSourceChanged);
                cb->TextChanged += gcnew EventHandler(this, &DropField::OnSourceChanged);
            }
            if (dp != nullptr) dp->ValueChanged += gcnew EventHandler(this, &DropField::OnSourceChanged);
            if (nu != nullptr) nu->ValueChanged += gcnew EventHandler(this, &DropField::OnSourceChanged);

            values = gcnew List<Object^>();
            labels = gcnew List<String^>();
            shown = gcnew List<int>();
        }

        // Alanda yazan metin
        String^ CurrentText()
        {
            ComboBox^ cb = dynamic_cast<ComboBox^>(Source);
            if (cb != nullptr)
            {
                if (cb->SelectedIndex >= 0) return cb->GetItemText(cb->SelectedItem);
                return cb->Text;
            }
            DateTimePicker^ dp = dynamic_cast<DateTimePicker^>(Source);
            if (dp != nullptr) return ShortDay(dp->Value);
            NumericUpDown^ nu = dynamic_cast<NumericUpDown^>(Source);
            if (nu != nullptr) return NumberText(nu->Value, nu->DecimalPlaces);
            return Source->Text;
        }

        static String^ DayLabel(DateTime d)
        {
            System::Globalization::CultureInfo^ tr = gcnew System::Globalization::CultureInfo(L"tr-TR");
            DateTime today = DateTime::Today;
            String^ text = d.ToString(L"d MMMM dddd", tr);
            if (d.Date == today) return L"Bugün · " + text;
            if (d.Date == today.AddDays(1)) return L"Yarın · " + text;
            return text;
        }

        // Alanda kisa gun: "Bugun · 9 Ara", "Yarin · 10 Ara", "11 Ara Cum" (liste uzun adi gosterir)
        static String^ ShortDay(DateTime d)
        {
            System::Globalization::CultureInfo^ tr = gcnew System::Globalization::CultureInfo(L"tr-TR");
            DateTime today = DateTime::Today;
            if (d.Date == today) return L"Bugün · " + d.ToString(L"d MMM", tr);
            if (d.Date == today.AddDays(1)) return L"Yarın · " + d.ToString(L"d MMM", tr);
            return d.ToString(L"d MMM ddd", tr);
        }

        static String^ NumberText(Decimal v, int places)
        {
            if (places <= 0) return Decimal::ToInt32(Decimal::Round(v, 0)).ToString();
            return v.ToString(L"N" + places.ToString(), gcnew System::Globalization::CultureInfo(L"tr-TR"));
        }

        void OpenPopup()
        {
            if (!Enabled) return;
            BuildChoices();
            if (labels->Count == 0) return;

            popup = gcnew ToolStripDropDown();
            ModernMenuRenderer::Apply(popup);
            popup->Padding = System::Windows::Forms::Padding(4, 6, 4, 6);
            popup->AutoClose = true;
            popup->Closed += gcnew ToolStripDropDownClosedEventHandler(this, &DropField::OnPopupClosed);

            list = gcnew PickList();
            int textW = 0;
            for each (String^ s in labels)
            {
                int w = TextRenderer::MeasureText(s, list->Font).Width;
                if (w > textW) textW = w;
            }
            // Yazi + tik isareti + kaydirma cubugu sigsin ("08:..." gibi kesilmesin)
            int width = Math::Max(Math::Max(Width, 150), Math::Min(560, textW + 96));
            int rows = Math::Min(labels->Count, 8);
            list->Size = System::Drawing::Size(width, rows * list->ItemHeight + 4);
            list->MouseUp += gcnew MouseEventHandler(this, &DropField::OnListMouseUp);
            list->KeyDown += gcnew KeyEventHandler(this, &DropField::OnListKeyDown);

            Panel^ box = gcnew Panel();
            box->BackColor = Color::White;
            int top = 0;
            filter = nullptr;
            if (labels->Count > 20)
            {
                // Uzun listelerde (bina, durak...) ustte arama kutusu
                filter = gcnew TextBox();
                filter->BorderStyle = System::Windows::Forms::BorderStyle::None;
                filter->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.0f);
                filter->BackColor = UiStyle::FieldFill();
                filter->ForeColor = UiTheme::RoseInk();
                filter->Location = Point(16, 10);
                filter->Width = width - 32;
                filter->TextChanged += gcnew EventHandler(this, &DropField::OnFilterChanged);
                filter->KeyDown += gcnew KeyEventHandler(this, &DropField::OnFilterKeyDown);
                Panel^ fbg = gcnew Panel();
                fbg->Location = Point(6, 4);
                fbg->Size = System::Drawing::Size(width - 12, 32);
                fbg->Paint += gcnew PaintEventHandler(this, &DropField::OnFilterPaint);
                box->Controls->Add(filter);
                box->Controls->Add(fbg);
                top = 42;
            }
            list->Location = Point(0, top);
            box->Controls->Add(list);
            box->Size = System::Drawing::Size(width, top + list->Height);

            FillList(L"");

            ToolStripControlHost^ host = gcnew ToolStripControlHost(box);
            host->Margin = System::Windows::Forms::Padding(0);
            host->Padding = System::Windows::Forms::Padding(0);
            host->AutoSize = false;
            host->Size = box->Size;
            popup->Items->Add(host);

            open = true;
            Invalidate();
            popup->Show(this, Point(0, Height + 4));
            if (filter != nullptr)
            {
                UiStyle::Cue(filter, L"Ara…");
                filter->Focus();
            }
            else list->Focus();
        }

        void Step(int delta)
        {
            BuildChoices();
            if (values->Count == 0) return;
            int i = currentIndex + delta;
            if (i < 0) i = 0;
            if (i >= values->Count) i = values->Count - 1;
            if (i != currentIndex) Apply(i);
        }

    protected:
        virtual bool IsInputKey(Keys keyData) override
        {
            Keys k = keyData & Keys::KeyCode;
            if (k == Keys::Up || k == Keys::Down) return true;
            return Control::IsInputKey(keyData);
        }

        virtual void OnKeyDown(KeyEventArgs^ e) override
        {
            Control::OnKeyDown(e);
            if (e->KeyCode == Keys::Up) { Step(-1); e->Handled = true; }
            else if (e->KeyCode == Keys::Down)
            {
                if (e->Alt) OpenPopup();
                else Step(1);
                e->Handled = true;
            }
            else if (e->KeyCode == Keys::Enter || e->KeyCode == Keys::Space || e->KeyCode == Keys::F4)
            {
                OpenPopup();
                e->Handled = true;
                e->SuppressKeyPress = true;
            }
        }

        virtual void OnMouseDown(MouseEventArgs^ e) override
        {
            Control::OnMouseDown(e);
            if (e->Button != System::Windows::Forms::MouseButtons::Left) return;
            Focus();
            if (justClosed && DateTime::Now.Subtract(closedAt).TotalMilliseconds < 250)
            {
                justClosed = false;   // ayni tiklama listeyi kapatip yeniden acmasin
                return;
            }
            OpenPopup();
        }

        virtual void OnMouseEnter(EventArgs^ e) override { Control::OnMouseEnter(e); hover = true; Invalidate(); }
        virtual void OnMouseLeave(EventArgs^ e) override { Control::OnMouseLeave(e); hover = false; Invalidate(); }
        virtual void OnGotFocus(EventArgs^ e) override { Control::OnGotFocus(e); Invalidate(); }
        virtual void OnHandleCreated(EventArgs^ e) override { Control::OnHandleCreated(e); SkinNative::KeepAbove(this, Source); }
        virtual void OnVisibleChanged(EventArgs^ e) override { Control::OnVisibleChanged(e); SkinNative::KeepAbove(this, Source); }
        virtual void OnLostFocus(EventArgs^ e) override { Control::OnLostFocus(e); Invalidate(); }
        virtual void OnEnabledChanged(EventArgs^ e) override { Control::OnEnabledChanged(e); Invalidate(); }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->Clear(BackOf(Parent));
            g->SmoothingMode = SmoothingMode::AntiAlias;
            float rad = Math::Min(11.0f, (Height - 1) / 2.0f);
            RectangleF r = RectangleF(0.5f, 0.5f, Width - 1.0f, Height - 1.0f);
            Color fill = Enabled ? Color::White : UiTheme::Mix(Color::White, UiStyle::Line(), 0.5f);
            UiStyle::FillRound(g, fill, r, rad);
            Color border = UiStyle::Line();
            float bw = 1.0f;
            if (open || Focused) { border = UiStyle::Accent(); bw = 1.6f; }
            else if (hover && Enabled) border = UiTheme::Mix(UiStyle::Line(), UiStyle::Accent(), 0.55f);
            UiStyle::DrawRound(g, border, bw, r, rad);

            Color tc = Enabled ? UiTheme::RoseInk() : UiStyle::Gray();
            TextRenderer::DrawText(g, CurrentText(), Font, Rectangle(10, 0, Width - 36, Height), tc,
                TextFormatFlags::Left | TextFormatFlags::VerticalCenter | TextFormatFlags::EndEllipsis | TextFormatFlags::SingleLine | TextFormatFlags::NoPrefix);
            // tek asagi bakan ok (aciksa yukari)
            wchar_t glyph = open ? (wchar_t)0xE70E : (wchar_t)0xE70D;
            Color ac = Enabled ? UiStyle::AccentText() : UiStyle::Gray();
            String^ fallback = L"v";
            if (open) fallback = L"^";
            UiStyle::DrawIcon(g, glyph, fallback, RectangleF(Width - 32.0f, 0.0f, 26.0f, (float)Height), ac, 9.0f);
        }

    private:
        ToolStripDropDown^ popup;
        PickList^ list;
        TextBox^ filter;
        List<Object^>^ values;     // secilebilecek degerler (indeks / tarih / sayi)
        List<String^>^ labels;     // ekranda yazanlar
        List<int>^ shown;          // listede gorunen -> labels sirasi
        int currentIndex;
        bool open;
        bool hover;
        bool justClosed;
        DateTime closedAt;

        static Color BackOf(Control^ c)
        {
            while (c != nullptr)
            {
                if (c->BackColor.A == 255) return c->BackColor;
                c = c->Parent;
            }
            return Color::White;
        }

        void BuildChoices()
        {
            values->Clear();
            labels->Clear();
            currentIndex = -1;
            ComboBox^ cb = dynamic_cast<ComboBox^>(Source);
            DateTimePicker^ dp = dynamic_cast<DateTimePicker^>(Source);
            NumericUpDown^ nu = dynamic_cast<NumericUpDown^>(Source);
            if (cb != nullptr)
            {
                for (int i = 0; i < cb->Items->Count; i++)
                {
                    values->Add(i);
                    labels->Add(cb->GetItemText(cb->Items[i]));
                }
                currentIndex = cb->SelectedIndex;
            }
            else if (dp != nullptr)
            {
                DateTime first = dp->MinDate.Date;
                DateTime last = dp->MaxDate.Date;
                if (last.Subtract(first).TotalDays > 31)
                {
                    first = DateTime::Today;
                    if (dp->Value.Date < first) first = dp->Value.Date;
                    last = first.AddDays(30);
                    if (last > dp->MaxDate.Date) last = dp->MaxDate.Date;
                }
                for (DateTime d = first; d <= last; d = d.AddDays(1))
                {
                    if (d.Date == dp->Value.Date) currentIndex = values->Count;
                    values->Add(d);
                    labels->Add(DayLabel(d));
                }
            }
            else if (nu != nullptr)
            {
                Decimal step = nu->Increment;
                if (step <= Decimal::Zero) step = Decimal::One;
                Decimal span = nu->Maximum - nu->Minimum;
                int count = Decimal::ToInt32(Decimal::Floor(span / step)) + 1;
                if (count > 40)
                {
                    step = Decimal::Ceiling(span / Decimal(39));
                    count = Decimal::ToInt32(Decimal::Floor(span / step)) + 1;
                }
                bool hasCurrent = false;
                for (int i = 0; i < count; i++)
                {
                    Decimal v = nu->Minimum + step * Decimal(i);
                    if (v > nu->Maximum) break;
                    if (!hasCurrent && v > nu->Value)
                    {
                        currentIndex = values->Count;
                        values->Add(nu->Value);
                        labels->Add(NumberText(nu->Value, nu->DecimalPlaces));
                        hasCurrent = true;
                    }
                    if (v == nu->Value) { currentIndex = values->Count; hasCurrent = true; }
                    values->Add(v);
                    labels->Add(NumberText(v, nu->DecimalPlaces));
                }
                if (!hasCurrent)
                {
                    currentIndex = values->Count;
                    values->Add(nu->Value);
                    labels->Add(NumberText(nu->Value, nu->DecimalPlaces));
                }
            }
        }

        void FillList(String^ query)
        {
            String^ q = UiStyle::Fold(query)->Trim();
            list->BeginUpdate();
            list->Items->Clear();
            shown->Clear();
            list->Current = -1;
            for (int i = 0; i < labels->Count; i++)
            {
                if (q->Length > 0 && UiStyle::Fold(labels[i])->IndexOf(q) < 0) continue;
                if (i == currentIndex) list->Current = shown->Count;
                shown->Add(i);
                list->Items->Add(labels[i]);
            }
            list->EndUpdate();
            if (list->Current >= 0) list->SelectedIndex = list->Current;
            else if (list->Items->Count > 0 && q->Length > 0) list->SelectedIndex = 0;
        }

        void Apply(int index)
        {
            if (index < 0 || index >= values->Count) return;
            ComboBox^ cb = dynamic_cast<ComboBox^>(Source);
            DateTimePicker^ dp = dynamic_cast<DateTimePicker^>(Source);
            NumericUpDown^ nu = dynamic_cast<NumericUpDown^>(Source);
            try
            {
                if (cb != nullptr) cb->SelectedIndex = safe_cast<int>(values[index]);
                else if (dp != nullptr)
                {
                    DateTime d = safe_cast<DateTime>(values[index]);
                    if (d < dp->MinDate) d = dp->MinDate;
                    if (d > dp->MaxDate) d = dp->MaxDate;
                    dp->Value = d;
                }
                else if (nu != nullptr)
                {
                    Decimal v = safe_cast<Decimal>(values[index]);
                    if (v < nu->Minimum) v = nu->Minimum;
                    if (v > nu->Maximum) v = nu->Maximum;
                    nu->Value = v;
                }
            }
            catch (Exception^) {}
            currentIndex = index;
            Invalidate();
        }

        void Choose(int listIndex)
        {
            if (listIndex < 0 || listIndex >= shown->Count) return;
            int i = shown[listIndex];
            if (popup != nullptr) popup->Close();
            Apply(i);
            Focus();
        }

        void OnListMouseUp(Object^ sender, MouseEventArgs^ e)
        {
            int i = list->IndexFromPoint(e->Location);
            if (i >= 0) Choose(i);
        }

        void OnListKeyDown(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Enter) { Choose(list->SelectedIndex); e->Handled = true; }
        }

        void OnFilterChanged(Object^ sender, EventArgs^ e)
        {
            FillList(filter->Text);
        }

        void OnFilterKeyDown(Object^ sender, KeyEventArgs^ e)
        {
            if (e->KeyCode == Keys::Down && list->Items->Count > 0)
            {
                list->Focus();
                if (list->SelectedIndex < 0) list->SelectedIndex = 0;
                e->Handled = true;
            }
            else if (e->KeyCode == Keys::Enter)
            {
                Choose(list->SelectedIndex >= 0 ? list->SelectedIndex : 0);
                e->Handled = true;
                e->SuppressKeyPress = true;
            }
        }

        void OnFilterPaint(Object^ sender, PaintEventArgs^ e)
        {
            Control^ c = safe_cast<Control^>(sender);
            Graphics^ g = e->Graphics;
            g->Clear(Color::White);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            UiStyle::FillRound(g, UiStyle::FieldFill(), RectangleF(0.5f, 0.5f, c->Width - 1.0f, c->Height - 1.0f), 10.0f);
            UiStyle::DrawRound(g, UiStyle::Line(), 1.0f, RectangleF(0.5f, 0.5f, c->Width - 1.0f, c->Height - 1.0f), 10.0f);
        }

        void OnPopupClosed(Object^ sender, ToolStripDropDownClosedEventArgs^ e)
        {
            open = false;
            justClosed = true;
            closedAt = DateTime::Now;
            Invalidate();
        }

        void OnSourceChanged(Object^ sender, EventArgs^ e) { Invalidate(); }
        void OnSourceVisible(Object^ sender, EventArgs^ e) { this->Visible = Source->Visible; SkinNative::KeepAbove(this, Source); }
        void OnSourceHandle(Object^ sender, EventArgs^ e) { SkinNative::KeepAbove(this, Source); }
        void OnSourceEnabled(Object^ sender, EventArgs^ e) { this->Enabled = Source->Enabled; }
        void OnSourceBounds(Object^ sender, EventArgs^ e) { this->Bounds = Source->Bounds; }
    };

    // ------------------------------------------------------------------
    //  SoftFrame: metin kutusunun arkasina cizilen yuvarlak cerceve.
    //  Metin kutusu yerinde kalir (cercevesiz), boylece Visible/Top gibi
    //  ayarlar eskisi gibi calisir; cerceve onu takip eder.
    // ------------------------------------------------------------------
    public ref class SoftFrame : public Control
    {
    public:
        TextBox^ Box;
        int PadX;
        int PadY;

        SoftFrame(TextBox^ t)
        {
            Box = t;
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::ResizeRedraw, true);
            this->Cursor = Cursors::IBeam;
            this->TabStop = false;
            Rectangle outer = t->Bounds;
            this->Anchor = t->Anchor;

            t->BorderStyle = System::Windows::Forms::BorderStyle::None;
            if (t->BackColor.A < 255) t->BackColor = Color::White;
            int innerH = t->Height;               // cercevesiz kutu yazi yuksekligine iner
            PadX = (outer.Height >= 30) ? 12 : 10;
            PadY = (outer.Height - innerH) / 2;
            if (PadY < 3)
            {
                PadY = 3;
                outer = Rectangle(outer.X, outer.Y - (6 - (outer.Height - innerH)) / 2, outer.Width, innerH + 6);
            }
            t->Bounds = Rectangle(outer.X + PadX, outer.Y + PadY, outer.Width - 2 * PadX, innerH);
            this->Bounds = outer;
            this->Visible = t->Visible;

            Control^ parent = t->Parent;
            int idx = parent->Controls->GetChildIndex(t);
            parent->Controls->Add(this);
            parent->Controls->SetChildIndex(this, idx + 1);   // kutunun hemen arkasinda

            t->GotFocus += gcnew EventHandler(this, &SoftFrame::OnBoxChanged);
            t->LostFocus += gcnew EventHandler(this, &SoftFrame::OnBoxChanged);
            t->BackColorChanged += gcnew EventHandler(this, &SoftFrame::OnBoxChanged);
            t->EnabledChanged += gcnew EventHandler(this, &SoftFrame::OnBoxChanged);
            t->ReadOnlyChanged += gcnew EventHandler(this, &SoftFrame::OnBoxChanged);
            t->VisibleChanged += gcnew EventHandler(this, &SoftFrame::OnBoxVisible);
            t->LocationChanged += gcnew EventHandler(this, &SoftFrame::OnBoxBounds);
            t->SizeChanged += gcnew EventHandler(this, &SoftFrame::OnBoxBounds);
            t->HandleCreated += gcnew EventHandler(this, &SoftFrame::OnBoxHandle);
            UpdateHole();
        }

        // Cercevenin ortasinda yazi kutusu kadar delik: cerceve hangi sirayla
        // olusursa olussun (gizli sekmelerde sonradan olusabiliyor) kutunun
        // ustunu ORTMEZ; yazi hep gorunur, tiklama hep kutuya gider.
        void UpdateHole()
        {
            if (Box == nullptr || Width <= 0 || Height <= 0) return;
            System::Drawing::Region^ rg = gcnew System::Drawing::Region(Rectangle(0, 0, Width, Height));
            if (Object::ReferenceEquals(Box->Parent, this->Parent))
            {
                Rectangle hole = Rectangle(Box->Left - Left, Box->Top - Top, Box->Width, Box->Height);
                hole.Intersect(Rectangle(0, 0, Width, Height));
                if (hole.Width > 0 && hole.Height > 0) rg->Exclude(hole);
            }
            System::Drawing::Region^ old = this->Region;
            this->Region = rg;
            if (old != nullptr) delete old;
        }

        property bool Error
        {
            bool get() { return error; }
            void set(bool v) { error = v; Invalidate(); }
        }

        // Kutunun altina cizilen ince renkli cubuk (sifre gucu gibi). 0: yok
        property float Meter
        {
            float get() { return meter; }
            void set(float v) { meter = v; Invalidate(); }
        }
        property Color MeterColor
        {
            Color get() { return meterColor; }
            void set(Color v) { meterColor = v; Invalidate(); }
        }

    protected:
        virtual void OnMouseDown(MouseEventArgs^ e) override
        {
            Control::OnMouseDown(e);
            if (Box->Enabled) Box->Focus();
        }

        virtual void OnSizeChanged(EventArgs^ e) override
        {
            Control::OnSizeChanged(e);
            UpdateHole();
        }

        virtual void OnLocationChanged(EventArgs^ e) override
        {
            Control::OnLocationChanged(e);
            UpdateHole();
        }

        virtual void OnHandleCreated(EventArgs^ e) override
        {
            Control::OnHandleCreated(e);
            UpdateHole();
            SkinNative::KeepAbove(Box, this);   // yazi kutusu cercevenin onunde
            Box->Invalidate();
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            Color back = Color::White;
            Control^ p = Parent;
            while (p != nullptr) { if (p->BackColor.A == 255) { back = p->BackColor; break; } p = p->Parent; }
            g->Clear(back);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            float rad = Math::Min(12.0f, (Height - 1) / 2.0f);
            RectangleF r = RectangleF(0.5f, 0.5f, Width - 1.0f, Height - 1.0f);
            UiStyle::FillRound(g, Box->BackColor, r, rad);
            bool focused = Box->Focused;
            Color border = error ? UiTheme::Clay() : (focused ? UiStyle::Accent() : UiStyle::Line());
            UiStyle::DrawRound(g, border, (focused || error) ? 1.6f : 1.0f, r, rad);
            if (meter > 0.0f)
            {
                float w = (Width - 2.0f * rad) * Math::Min(1.0f, meter);
                UiStyle::FillRound(g, meterColor, RectangleF(rad, Height - 4.0f, w, 2.5f), 1.2f);
            }
        }

    private:
        bool error;
        float meter;
        Color meterColor;

        void OnBoxChanged(Object^ sender, EventArgs^ e) { Invalidate(); }
        void OnBoxVisible(Object^ sender, EventArgs^ e) { this->Visible = Box->Visible; UpdateHole(); SkinNative::KeepAbove(Box, this); }
        void OnBoxHandle(Object^ sender, EventArgs^ e) { SkinNative::KeepAbove(Box, this); Invalidate(); }
        void OnBoxBounds(Object^ sender, EventArgs^ e)
        {
            this->Bounds = Rectangle(Box->Left - PadX, Box->Top - PadY, Box->Width + 2 * PadX, Box->Height + 2 * PadY);
            UpdateHole();
        }
    };

    // ------------------------------------------------------------------
    //  Bilgi noktasi: yuvarlak icinde "i"; ustune gelince aciklama
    // ------------------------------------------------------------------
    public ref class InfoDot : public Control
    {
    public:
        String^ Tip;

        InfoDot(String^ tip)
        {
            Tip = tip;
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer |
                ControlStyles::SupportsTransparentBackColor, true);
            this->Size = System::Drawing::Size(18, 18);
            this->Cursor = Cursors::Hand;
            this->TabStop = false;
            this->BackColor = Color::Transparent;
        }

        static ToolTip^ Tips()
        {
            if (tips == nullptr)
            {
                tips = gcnew ToolTip();
                tips->InitialDelay = 120;
                tips->ReshowDelay = 60;
                tips->AutoPopDelay = 20000;
                tips->ToolTipTitle = L"Bilgi";
                tips->ToolTipIcon = ToolTipIcon::Info;
            }
            return tips;
        }

    protected:
        virtual void OnMouseEnter(EventArgs^ e) override
        {
            Control::OnMouseEnter(e);
            hover = true;
            Invalidate();
            Tips()->Show(Tip, this, Width + 4, 0, 20000);
        }

        virtual void OnMouseLeave(EventArgs^ e) override
        {
            Control::OnMouseLeave(e);
            hover = false;
            Invalidate();
            Tips()->Hide(this);
        }

        virtual void OnMouseDown(MouseEventArgs^ e) override
        {
            Control::OnMouseDown(e);
            Tips()->Show(Tip, this, Width + 4, 0, 20000);
        }

        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            Color c = hover ? UiStyle::Accent() : UiTheme::Mix(UiStyle::Accent(), Color::White, 0.25f);
            SolidBrush^ b = gcnew SolidBrush(hover ? c : Color::White);
            g->FillEllipse(b, 1, 1, Width - 3, Height - 3);
            delete b;
            Pen^ pen = gcnew Pen(c, 1.4f);
            g->DrawEllipse(pen, 1, 1, Width - 3, Height - 3);
            delete pen;
            System::Drawing::Font^ f = gcnew System::Drawing::Font(L"Georgia", 8.5f, FontStyle::Bold | FontStyle::Italic);
            TextRenderer::DrawText(g, L"i", f, Rectangle(0, 0, Width - 1, Height - 1), hover ? Color::White : c,
                TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::NoPadding);
            delete f;
        }

    private:
        static ToolTip^ tips;
        bool hover;
    };

    // ------------------------------------------------------------------
    //  Sayfa gecisi: eski goruntu yavasca solarken yenisi hafifce yukari kayar
    // ------------------------------------------------------------------
    public ref class FadeOverlay : public Control
    {
    public:
        FadeOverlay(Bitmap^ before, Rectangle beforeR, Bitmap^ after, Rectangle afterR, Color back, int ms)
        {
            this->before = before;
            this->after = after;
            this->beforeR = beforeR;
            this->afterR = afterR;
            this->back = back;
            this->ms = ms;
            SetStyle(ControlStyles::UserPaint | ControlStyles::AllPaintingInWmPaint | ControlStyles::OptimizedDoubleBuffer, true);
            started = DateTime::Now;
            timer = gcnew System::Windows::Forms::Timer();
            timer->Interval = 15;
            timer->Tick += gcnew EventHandler(this, &FadeOverlay::OnTick);
            timer->Start();
        }

    protected:
        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Graphics^ g = e->Graphics;
            g->Clear(back);
            float k = Eased();
            int dy = (int)Math::Round(10.0 * (1.0 - k));
            g->DrawImage(after, afterR.X, afterR.Y + dy, afterR.Width, afterR.Height);
            if (k < 1.0f)
            {
                System::Drawing::Imaging::ColorMatrix^ cm = gcnew System::Drawing::Imaging::ColorMatrix();
                cm->Matrix33 = 1.0f - k;
                System::Drawing::Imaging::ImageAttributes^ ia = gcnew System::Drawing::Imaging::ImageAttributes();
                ia->SetColorMatrix(cm);
                g->DrawImage(before, beforeR, 0, 0, before->Width, before->Height, GraphicsUnit::Pixel, ia);
                delete ia;
            }
        }

    private:
        Bitmap^ before;
        Bitmap^ after;
        Rectangle beforeR;
        Rectangle afterR;
        Color back;
        int ms;
        DateTime started;
        System::Windows::Forms::Timer^ timer;

        float Eased()
        {
            double t = DateTime::Now.Subtract(started).TotalMilliseconds / (double)ms;
            if (t > 1.0) t = 1.0;
            if (t < 0.0) t = 0.0;
            return (float)(1.0 - Math::Pow(1.0 - t, 3.0));   // yavaslayarak biter
        }

        void OnTick(Object^ sender, EventArgs^ e)
        {
            if (Eased() >= 1.0f)
            {
                timer->Stop();
                Control^ p = Parent;
                if (p != nullptr) p->Controls->Remove(this);
                delete timer;
                delete before;
                delete after;
                delete this;
                return;
            }
            Invalidate();
        }
    };

    // ------------------------------------------------------------------
    //  UiSkin: hepsini bir agaca uygulayan yardimci
    // ------------------------------------------------------------------
    public ref class UiSkin abstract sealed
    {
    private:
        static Dictionary<Control^, SkinState^>^ states;
        static List<Control^>^ animating;
        static System::Windows::Forms::Timer^ animTimer;
        static Dictionary<Control^, int>^ smooth;
        static List<Control^>^ smoothParents;
        static Dictionary<Control^, Bitmap^>^ fadeBefore;
        static Dictionary<Control^, Object^>^ fadeBounds;
        static System::Reflection::MethodInfo^ serBack;
        static System::Reflection::MethodInfo^ serFore;
        static List<Control^>^ excluded;

        static Dictionary<Control^, SkinState^>^ States()
        {
            if (states == nullptr) states = gcnew Dictionary<Control^, SkinState^>();
            return states;
        }

        static SkinState^ StateOf(Control^ c)
        {
            SkinState^ s = nullptr;
            if (!States()->TryGetValue(c, s))
            {
                s = gcnew SkinState();
                States()->Add(c, s);
            }
            return s;
        }

        static bool Explicit(System::Reflection::MethodInfo^ mi, Control^ c)
        {
            if (mi == nullptr) return true;
            try { return safe_cast<bool>(mi->Invoke(c, nullptr)); }
            catch (Exception^) { return true; }
        }

        static void EnsureReflection()
        {
            if (serBack != nullptr) return;
            System::Reflection::BindingFlags f = System::Reflection::BindingFlags::NonPublic | System::Reflection::BindingFlags::Public |
                System::Reflection::BindingFlags::Instance;
            serBack = Control::typeid->GetMethod(L"ShouldSerializeBackColor", f);
            serFore = Control::typeid->GetMethod(L"ShouldSerializeForeColor", f);
        }

        static Color MapIf(Color c)
        {
            if (c.IsEmpty || c.A == 0) return c;
            return UiTheme::Map(c);
        }

        static void MapStyle(DataGridViewCellStyle^ s)
        {
            if (s == nullptr) return;
            s->BackColor = MapIf(s->BackColor);
            s->ForeColor = MapIf(s->ForeColor);
            s->SelectionBackColor = MapIf(s->SelectionBackColor);
            s->SelectionForeColor = MapIf(s->SelectionForeColor);
        }

        static Color ParentBack(Control^ c)
        {
            Control^ p = c->Parent;
            while (p != nullptr)
            {
                if (p->BackColor.A == 255) return p->BackColor;
                p = p->Parent;
            }
            return Color::White;
        }

        static void EnsureAnim()
        {
            if (animTimer != nullptr) return;
            animating = gcnew List<Control^>();
            animTimer = gcnew System::Windows::Forms::Timer();
            animTimer->Interval = 15;
            animTimer->Tick += gcnew EventHandler(&UiSkin::OnAnimTick);
        }

        static void Animate(Control^ c)
        {
            EnsureAnim();
            if (!animating->Contains(c)) animating->Add(c);
            if (!animTimer->Enabled) animTimer->Start();
        }

        static void OnAnimTick(Object^ sender, EventArgs^ e)
        {
            for (int i = animating->Count - 1; i >= 0; i--)
            {
                Control^ c = animating[i];
                SkinState^ s = StateOf(c);
                float next = s->hover + (s->target - s->hover) * 0.22f;
                if (Math::Abs(s->target - next) < 0.03f) next = s->target;
                s->hover = next;
                if (!c->IsDisposed) c->Invalidate();
                if (next == s->target) animating->RemoveAt(i);
            }
            if (animating->Count == 0) animTimer->Stop();
        }

        static void OnHoverEnter(Object^ sender, EventArgs^ e)
        {
            Control^ c = safe_cast<Control^>(sender);
            StateOf(c)->target = 1.0f;
            Animate(c);
        }

        static void OnHoverLeave(Object^ sender, EventArgs^ e)
        {
            Control^ c = safe_cast<Control^>(sender);
            SkinState^ s = StateOf(c);
            s->target = 0.0f;
            s->down = false;
            Animate(c);
        }

        static void OnPressDown(Object^ sender, MouseEventArgs^ e)
        {
            Control^ c = safe_cast<Control^>(sender);
            StateOf(c)->down = true;
            c->Invalidate();
        }

        static void OnPressUp(Object^ sender, MouseEventArgs^ e)
        {
            Control^ c = safe_cast<Control^>(sender);
            StateOf(c)->down = false;
            c->Invalidate();
        }

        static float RadiusFor(Control^ c)
        {
            float h = (float)c->Height;
            return Math::Min(14.0f, (h - 1.0f) / 2.0f);
        }

        static TextFormatFlags AlignFlags(ContentAlignment a)
        {
            TextFormatFlags f = TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix;
            int v = (int)a;
            if ((v & 0x111) != 0) f = f | TextFormatFlags::Left;               // ...Left
            else if ((v & 0x444) != 0) f = f | TextFormatFlags::Right;         // ...Right
            else f = f | TextFormatFlags::HorizontalCenter;
            if ((v & 0x007) != 0) f = f | TextFormatFlags::Top;                // Top...
            else if ((v & 0x700) != 0) f = f | TextFormatFlags::Bottom;        // Bottom...
            else f = f | TextFormatFlags::VerticalCenter;
            return f;
        }

        // ---------------- Dugme cizimi ----------------
        static void OnButtonPaint(Object^ sender, PaintEventArgs^ e)
        {
            ButtonBase^ b = safe_cast<ButtonBase^>(sender);
            Graphics^ g = e->Graphics;
            Color back = ParentBack(b);
            g->Clear(back);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            SkinState^ s = StateOf(b);

            Color fill = b->BackColor;
            if (fill.A < 255) fill = back;
            Color hov = b->FlatAppearance->MouseOverBackColor;
            if (hov.IsEmpty) hov = UiTheme::Mix(fill, UiTheme::RoseInk(), 0.07f);
            if (s->hover > 0.0f) fill = UiTheme::Mix(fill, hov, s->hover);
            if (s->down) fill = UiTheme::Mix(fill, UiTheme::RoseInk(), 0.12f);

            Color text = b->ForeColor;
            // Beyaz yazi okunmuyorsa zemini biraz koyulastir
            if (UiTheme::Luminance(text) > 0.8 && UiTheme::Contrast(fill, text) < 4.0) fill = UiTheme::ForWhiteText(fill);
            if (!b->Enabled)
            {
                fill = UiTheme::Mix(fill, Color::White, 0.45f);
                text = UiTheme::Mix(text, fill, 0.45f);
            }

            float rad = RadiusFor(b);
            RectangleF r = RectangleF(0.5f, 0.5f, b->Width - 1.0f, b->Height - 1.0f);
            bool sameAsBack = fill.ToArgb() == back.ToArgb();
            UiStyle::FillRound(g, fill, r, rad);
            if (b->FlatStyle == FlatStyle::Flat && b->FlatAppearance->BorderSize > 0)
            {
                Color bc = b->FlatAppearance->BorderColor;
                if (bc.IsEmpty) bc = UiTheme::Mix(fill, UiTheme::RoseInk(), 0.15f);
                UiStyle::DrawRound(g, bc, 1.0f, r, rad);
            }
            else if (sameAsBack && s->hover > 0.0f)
                UiStyle::DrawRound(g, UiTheme::Mix(back, UiStyle::Accent(), 0.3f * s->hover), 1.0f, r, rad);

            Rectangle rc = Rectangle(b->Padding.Left + 6, b->Padding.Top, b->Width - b->Padding.Horizontal - 12, b->Height - b->Padding.Vertical);
            if (b->Image != nullptr)
            {
                Image^ img = b->Image;
                if (String::IsNullOrEmpty(b->Text))
                    g->DrawImage(img, (b->Width - img->Width) / 2, (b->Height - img->Height) / 2, img->Width, img->Height);
                else
                {
                    int x = rc.X + 4;
                    g->DrawImage(img, x, (b->Height - img->Height) / 2, img->Width, img->Height);
                    rc = Rectangle(x + img->Width + 6, rc.Y, rc.Right - (x + img->Width + 6), rc.Height);
                }
            }
            if (!String::IsNullOrEmpty(b->Text))
            {
                TextFormatFlags f = AlignFlags(b->TextAlign);
                if (b->Text->IndexOf(L'\n') < 0) f = f | TextFormatFlags::SingleLine;
                else f = f | TextFormatFlags::WordBreak;
                TextRenderer::DrawText(g, b->Text, b->Font, rc, text, f);
            }
        }

        // ---------------- Onay kutusu / secenek cizimi ----------------
        static void OnCheckPaint(Object^ sender, PaintEventArgs^ e)
        {
            ButtonBase^ b = safe_cast<ButtonBase^>(sender);
            CheckBox^ cb = dynamic_cast<CheckBox^>(b);
            RadioButton^ rb = dynamic_cast<RadioButton^>(b);
            bool on = (cb != nullptr) ? cb->Checked : (rb != nullptr && rb->Checked);
            Graphics^ g = e->Graphics;
            Color back = b->BackColor.A == 255 ? b->BackColor : ParentBack(b);
            g->Clear(back);
            g->SmoothingMode = SmoothingMode::AntiAlias;
            SkinState^ s = StateOf(b);
            Color accent = UiStyle::Accent();
            int box = 18;
            int y = (b->Height - box) / 2;
            RectangleF r = RectangleF(1.0f, (float)y, (float)box, (float)box);
            float rad = (rb != nullptr) ? box / 2.0f : 6.0f;
            if (on)
            {
                Color f = UiTheme::ForWhiteText(accent);
                if (!b->Enabled) f = UiTheme::Mix(f, Color::White, 0.5f);
                UiStyle::FillRound(g, f, r, rad);
                if (rb != nullptr)
                {
                    SolidBrush^ w = gcnew SolidBrush(Color::White);
                    g->FillEllipse(w, r.X + 5.5f, r.Y + 5.5f, 7.0f, 7.0f);
                    delete w;
                }
                else
                {
                    Pen^ p = gcnew Pen(Color::White, 2.2f);
                    p->StartCap = LineCap::Round;
                    p->EndCap = LineCap::Round;
                    p->LineJoin = LineJoin::Round;
                    cli::array<PointF>^ pts = gcnew cli::array<PointF> {
                        PointF(r.X + 4.5f, r.Y + 9.5f), PointF(r.X + 7.8f, r.Y + 12.8f), PointF(r.X + 13.6f, r.Y + 5.8f) };
                    g->DrawLines(p, pts);
                    delete p;
                }
            }
            else
            {
                UiStyle::FillRound(g, Color::White, r, rad);
                Color bc = UiTheme::Mix(UiStyle::Line(), accent, 0.25f + 0.55f * s->hover);
                UiStyle::DrawRound(g, bc, 1.4f, r, rad);
            }
            Color tc = b->Enabled ? b->ForeColor : UiStyle::Gray();
            Rectangle tr = Rectangle(box + 8, 0, b->Width - box - 8, b->Height);
            TextFormatFlags f2 = TextFormatFlags::Left | TextFormatFlags::VerticalCenter | TextFormatFlags::EndEllipsis | TextFormatFlags::NoPrefix;
            if (b->Text->IndexOf(L'\n') < 0) f2 = f2 | TextFormatFlags::SingleLine;
            else f2 = f2 | TextFormatFlags::WordBreak;
            TextRenderer::DrawText(g, b->Text, b->Font, tr, tc, f2);
        }

        // ---------------- Yuvarlak panellerin kenarini yumusat ----------------
        static void OnSmoothParentPaint(Object^ sender, PaintEventArgs^ e)
        {
            Control^ parent = safe_cast<Control^>(sender);
            Graphics^ g = e->Graphics;
            SmoothingMode old = g->SmoothingMode;
            g->SmoothingMode = SmoothingMode::AntiAlias;
            for each (Control^ c in parent->Controls)
            {
                int r = 0;
                if (!c->Visible || !smooth->TryGetValue(c, r)) continue;
                Color col = c->BackColor;
                DataGridView^ dg = dynamic_cast<DataGridView^>(c);
                if (dg != nullptr) col = dg->BackgroundColor;
                if (col.A < 255) continue;
                float rad = (r < 0) ? Math::Min(c->Width, c->Height) / 2.0f : (float)r;
                UiStyle::FillRound(g, col, RectangleF(c->Left - 0.4f, c->Top - 0.4f, c->Width + 0.8f, c->Height + 0.8f), rad + 0.4f);
            }
            g->SmoothingMode = old;
        }

        static void SmoothEdge(Control^ c, int radius)
        {
            if (c->Parent == nullptr) return;
            if (smooth == nullptr) { smooth = gcnew Dictionary<Control^, int>(); smoothParents = gcnew List<Control^>(); }
            smooth[c] = radius;
            if (!smoothParents->Contains(c->Parent))
            {
                smoothParents->Add(c->Parent);
                c->Parent->Paint += gcnew PaintEventHandler(&UiSkin::OnSmoothParentPaint);
            }
        }

        static bool Skip(Control^ c)
        {
            if (c == nullptr) return true;
            if (excluded != nullptr && excluded->Contains(c)) return true;
            String^ tag = dynamic_cast<String^>(c->Tag);
            if (tag != nullptr && tag->Contains(L"noskin")) return true;
            return false;
        }

        static void ApplyOne(Control^ c)
        {
            if (Skip(c)) return;

            // El isareti
            if (dynamic_cast<ButtonBase^>(c) != nullptr || dynamic_cast<LinkLabel^>(c) != nullptr)
                c->Cursor = Cursors::Hand;
            String^ tag = dynamic_cast<String^>(c->Tag);
            if (tag != nullptr && (tag->Contains(L"card") || tag->Contains(L"btn") || tag->Contains(L"circle")))
                c->Cursor = Cursors::Hand;

            // Dugmeler ve onay kutulari
            ButtonBase^ b = dynamic_cast<ButtonBase^>(c);
            if (b != nullptr && dynamic_cast<PillButton^>(c) == nullptr)
            {
                CheckBox^ cb = dynamic_cast<CheckBox^>(c);
                RadioButton^ rb = dynamic_cast<RadioButton^>(c);
                bool chip = (cb != nullptr && cb->Appearance == System::Windows::Forms::Appearance::Button) ||
                    (rb != nullptr && rb->Appearance == System::Windows::Forms::Appearance::Button);
                bool plainCheck = (cb != nullptr || rb != nullptr) && !chip;
                bool paintable = plainCheck || chip || b->FlatStyle == FlatStyle::Flat || b->FlatStyle == FlatStyle::Popup;
                if (paintable)
                {
                    UiFx::SetDoubleBuffered(b);
                    if (!plainCheck && UiFx::HasRadius(b)) UiFx::Unround(b);
                    b->MouseEnter += gcnew EventHandler(&UiSkin::OnHoverEnter);
                    b->MouseLeave += gcnew EventHandler(&UiSkin::OnHoverLeave);
                    b->MouseDown += gcnew MouseEventHandler(&UiSkin::OnPressDown);
                    b->MouseUp += gcnew MouseEventHandler(&UiSkin::OnPressUp);
                    if (plainCheck) b->Paint += gcnew PaintEventHandler(&UiSkin::OnCheckPaint);
                    else b->Paint += gcnew PaintEventHandler(&UiSkin::OnButtonPaint);
                }
                return;
            }

            // Acilir kutular
            if (dynamic_cast<ComboBox^>(c) != nullptr || dynamic_cast<DateTimePicker^>(c) != nullptr ||
                dynamic_cast<NumericUpDown^>(c) != nullptr)
            {
                if (c->Parent != nullptr) gcnew DropField(c);
                return;
            }

            // Metin kutulari (tek satir)
            TextBox^ t = dynamic_cast<TextBox^>(c);
            if (t != nullptr)
            {
                if (!t->Multiline && t->Parent != nullptr && t->BorderStyle != System::Windows::Forms::BorderStyle::None)
                    gcnew SoftFrame(t);
                return;
            }

            // Region ile yuvarlanmis paneller: kenar yumusatma
            if (UiFx::HasRadius(c)) SmoothEdge(c, UiFx::RadiusOf(c));
        }

        static void Collect(Control^ root, List<Control^>^ all)
        {
            for each (Control^ c in root->Controls)
            {
                all->Add(c);
                if (dynamic_cast<DataGridView^>(c) == nullptr && dynamic_cast<NumericUpDown^>(c) == nullptr &&
                    dynamic_cast<ComboBox^>(c) == nullptr && dynamic_cast<DateTimePicker^>(c) == nullptr)
                    Collect(c, all);
            }
        }

    public:
        // Kendi cizimi olan kontroller (ornegin zil dugmesi) atlanir
        static void Exclude(Control^ c)
        {
            if (excluded == nullptr) excluded = gcnew List<Control^>();
            if (c != nullptr && !excluded->Contains(c)) excluded->Add(c);
        }

        // ---------------- Renkleri temaya cevir ----------------
        static void MapControl(Control^ c)
        {
            EnsureReflection();
            if (Explicit(serBack, c)) c->BackColor = MapIf(c->BackColor);
            if (Explicit(serFore, c)) c->ForeColor = MapIf(c->ForeColor);
            ButtonBase^ b = dynamic_cast<ButtonBase^>(c);
            if (b != nullptr)
            {
                FlatButtonAppearance^ fa = b->FlatAppearance;
                fa->BorderColor = MapIf(fa->BorderColor);
                fa->MouseOverBackColor = MapIf(fa->MouseOverBackColor);
                fa->MouseDownBackColor = MapIf(fa->MouseDownBackColor);
                fa->CheckedBackColor = MapIf(fa->CheckedBackColor);
            }
            LinkLabel^ ll = dynamic_cast<LinkLabel^>(c);
            if (ll != nullptr)
            {
                ll->LinkColor = MapIf(ll->LinkColor);
                ll->ActiveLinkColor = MapIf(ll->ActiveLinkColor);
                ll->VisitedLinkColor = MapIf(ll->VisitedLinkColor);
            }
            DataGridView^ dg = dynamic_cast<DataGridView^>(c);
            if (dg != nullptr)
            {
                dg->BackgroundColor = MapIf(dg->BackgroundColor);
                dg->GridColor = MapIf(dg->GridColor);
                MapStyle(dg->DefaultCellStyle);
                MapStyle(dg->ColumnHeadersDefaultCellStyle);
                MapStyle(dg->RowHeadersDefaultCellStyle);
                MapStyle(dg->AlternatingRowsDefaultCellStyle);
                MapStyle(dg->RowsDefaultCellStyle);
            }
        }

        static void MapTree(Control^ root)
        {
            if (root == nullptr || UiTheme::Off) return;
            MapControl(root);
            for each (Control^ c in root->Controls) MapTree(c);
        }

        // ---------------- Yumusak gorunumu uygula ----------------
        static void Apply(Control^ root)
        {
            if (root == nullptr) return;
            List<Control^>^ all = gcnew List<Control^>();
            Collect(root, all);
            for each (Control^ c in all) ApplyOne(c);
        }

        // Metin kutusunun yuvarlak cercevesi (yoksa nullptr)
        static SoftFrame^ FrameOf(TextBox^ t)
        {
            if (t == nullptr || t->Parent == nullptr) return nullptr;
            for each (Control^ c in t->Parent->Controls)
            {
                SoftFrame^ f = dynamic_cast<SoftFrame^>(c);
                if (f != nullptr && Object::ReferenceEquals(f->Box, t)) return f;
            }
            return nullptr;
        }

        // Tek bir kontrole (sonradan eklenenler icin)
        static void ApplyTo(Control^ c)
        {
            ApplyOne(c);
        }

        // (i) bilgi noktasi: kontrolun sagina eklenir
        static InfoDot^ AddInfo(Control^ beside, String^ text, int gap)
        {
            if (beside == nullptr || beside->Parent == nullptr) return nullptr;
            InfoDot^ d = gcnew InfoDot(text);
            d->Location = Point(beside->Right + gap, beside->Top + (beside->Height - d->Height) / 2);
            d->Anchor = beside->Anchor;
            beside->Parent->Controls->Add(d);
            d->BringToFront();
            return d;
        }

        static InfoDot^ AddInfoAt(Control^ parent, int x, int y, String^ text)
        {
            if (parent == nullptr) return nullptr;
            InfoDot^ d = gcnew InfoDot(text);
            d->Location = Point(x, y);
            parent->Controls->Add(d);
            d->BringToFront();
            return d;
        }

        // ---------------- Yumusak sayfa gecisi ----------------
        static Bitmap^ Snapshot(Control^ c)
        {
            if (c == nullptr || c->Width <= 0 || c->Height <= 0 || !c->IsHandleCreated || !c->Visible) return nullptr;
            try
            {
                Bitmap^ bmp = gcnew Bitmap(c->Width, c->Height);
                c->DrawToBitmap(bmp, Rectangle(0, 0, c->Width, c->Height));
                return bmp;
            }
            catch (Exception^) { return nullptr; }
        }

        static void BeginFade(Control^ target)
        {
            if (fadeBefore == nullptr) { fadeBefore = gcnew Dictionary<Control^, Bitmap^>(); fadeBounds = gcnew Dictionary<Control^, Object^>(); }
            Bitmap^ b = Snapshot(target);
            if (b == nullptr) return;
            Bitmap^ old = nullptr;
            if (fadeBefore->TryGetValue(target, old) && old != nullptr) delete old;
            fadeBefore[target] = b;
            fadeBounds[target] = target->Bounds;
        }

        static void EndFade(Control^ target, int ms)
        {
            if (fadeBefore == nullptr || !fadeBefore->ContainsKey(target)) return;
            Bitmap^ before = fadeBefore[target];
            Rectangle br = safe_cast<Rectangle>(fadeBounds[target]);
            fadeBefore->Remove(target);
            fadeBounds->Remove(target);
            Control^ parent = target->Parent;
            if (parent == nullptr || before == nullptr) { if (before != nullptr) delete before; return; }
            target->PerformLayout();
            Bitmap^ after = Snapshot(target);
            if (after == nullptr) { delete before; return; }
            Rectangle ar = target->Bounds;
            Rectangle u = Rectangle::Union(br, ar);
            Color back = Color::White;
            Control^ p = parent;
            while (p != nullptr) { if (p->BackColor.A == 255) { back = p->BackColor; break; } p = p->Parent; }
            FadeOverlay^ o = gcnew FadeOverlay(before, Rectangle(br.X - u.X, br.Y - u.Y, br.Width, br.Height),
                after, Rectangle(ar.X - u.X, ar.Y - u.Y, ar.Width, ar.Height), back, ms);
            o->Bounds = u;
            parent->Controls->Add(o);
            o->BringToFront();
        }
    };
}
