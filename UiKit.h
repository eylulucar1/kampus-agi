#pragma once
#include "UiTheme.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

// Kampus Agi - ortak arayuz yardimcilari
public ref class UiKit abstract sealed
{
public:
    // ---- Renk paleti ----
    static property Color Emerald { Color get() { return CampusReservationNetwork::UiTheme::Argb(13, 118, 108); } }
    static property Color Coral { Color get() { return CampusReservationNetwork::UiTheme::Argb(255, 134, 94); } }
    static property Color Lavender { Color get() { return CampusReservationNetwork::UiTheme::Argb(237, 233, 254); } }
    static property Color PurpleText { Color get() { return CampusReservationNetwork::UiTheme::Argb(92, 78, 200); } }
    static property Color MapGreen { Color get() { return CampusReservationNetwork::UiTheme::Argb(188, 234, 213); } }
    static property Color Navy { Color get() { return CampusReservationNetwork::UiTheme::Argb(24, 39, 71); } }
    static property Color Gray { Color get() { return CampusReservationNetwork::UiTheme::Argb(90, 98, 130); } }

    // ---- Beyaz yuvarlak kose kart ----
    static Panel^ MakeCard(Control^ parent, int x, int y, int w, int h)
    {
        Panel^ p = gcnew Panel();
        p->Location = Point(x, y);
        p->Size = System::Drawing::Size(w, h);
        p->BackColor = Color::White;
        parent->Controls->Add(p);
        Round(p, 14);
        return p;
    }

    // ---- Etiket ----
    static Label^ MakeLabel(Control^ parent, String^ text, int x, int y,
        float size, bool bold, Color color)
    {
        Label^ l = gcnew Label();
        l->AutoSize = true;
        l->Text = text;
        l->Location = Point(x, y);
        l->ForeColor = color;
        l->Font = gcnew System::Drawing::Font("Segoe UI", size,
            bold ? FontStyle::Bold : FontStyle::Regular);
        parent->Controls->Add(l);
        return l;
    }

    // ---- Duz (flat) buton ----
    static Button^ MakeButton(Control^ parent, String^ text, int x, int y,
        int w, int h, Color back, Color fore)
    {
        Button^ b = gcnew Button();
        b->Text = text;
        b->Location = Point(x, y);
        b->Size = System::Drawing::Size(w, h);
        b->FlatStyle = FlatStyle::Flat;
        b->FlatAppearance->BorderSize = 0;
        b->UseVisualStyleBackColor = false;
        b->BackColor = back;
        b->ForeColor = fore;
        b->Cursor = Cursors::Hand;
        b->Font = gcnew System::Drawing::Font("Segoe UI", 10.0f, FontStyle::Bold);
        parent->Controls->Add(b);
        Round(b, 10);
        return b;
    }

    // ---- Acilir liste ----
    static ComboBox^ MakeCombo(Control^ parent, int x, int y, int w, array<String^>^ items)
    {
        ComboBox^ c = gcnew ComboBox();
        c->DropDownStyle = ComboBoxStyle::DropDownList;
        c->Location = Point(x, y);
        c->Width = w;
        for each (String ^ s in items)
            c->Items->Add(s);
        parent->Controls->Add(c);
        return c;
    }

    // ---- Onay kutusu ----
    static CheckBox^ MakeCheck(Control^ parent, String^ text, int x, int y, bool isChecked)
    {
        CheckBox^ c = gcnew CheckBox();
        c->Text = text;
        c->AutoSize = true;
        c->Location = Point(x, y);
        c->ForeColor = Navy;
        c->Checked = isChecked;
        parent->Controls->Add(c);
        return c;
    }

    // ---- Pencere buyuyunce sagda kalsin ----
    static void StickRight(Control^ c)
    {
        c->Anchor = AnchorStyles::Top | AnchorStyles::Right;
    }

    // ---- Yuvarlak koseler ----
    // radius = koselerin yuvarlakligi. Boyut degisirse (ekran olcegi) kendini yeniler.
    static void Round(Control^ c, int radius)
    {
        c->Tag = radius;
        c->SizeChanged += gcnew EventHandler(&UiKit::ApplyRound);
        ApplyRound(c, nullptr);
    }

    // Tam daire (kare kontrolu daire yapar, avatar icin)
    static void Circle(Control^ c)
    {
        Round(c, -1);
    }

    static void ApplyRound(Object^ sender, EventArgs^ e)
    {
        Control^ c = safe_cast<Control^>(sender);
        int r = safe_cast<int>(c->Tag);
        if (r < 0) r = Math::Min(c->Width, c->Height) / 2;
        int d = r * 2;
        if (d <= 0 || c->Width < d || c->Height < d) return;

        System::Drawing::Drawing2D::GraphicsPath^ path =
            gcnew System::Drawing::Drawing2D::GraphicsPath();
        path->AddArc(0, 0, d, d, 180, 90);
        path->AddArc(c->Width - d, 0, d, d, 270, 90);
        path->AddArc(c->Width - d, c->Height - d, d, d, 0, 90);
        path->AddArc(0, c->Height - d, d, d, 90, 90);
        path->CloseFigure();
        c->Region = gcnew System::Drawing::Region(path);
    }
};