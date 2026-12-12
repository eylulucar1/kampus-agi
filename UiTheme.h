#pragma once
// =====================================================================
//  UiTheme.h  -  Kampus Agi canli renk paleti
//
//  Turkuaz, mor, mavi, mercan, sari... tasarimdaki canli renkler
//  OLDUGU GIBI kullanilir (renk donusturme yok). Burada sadece ortak
//  renkler ve okunurluk yardimcilari var:
//    UiTheme::Argb(13, 118, 108)   -> Color::FromArgb ile ayni
//    UiTheme::ForWhiteText(renk)   -> beyaz yazi okunmuyorsa biraz koyulastirir
//    UiTheme::TextOn(renk)         -> dolgu ustunde beyaz mi lacivert mi yazi
// =====================================================================

namespace CampusReservationNetwork {

    using namespace System;
    using namespace System::Drawing;

    public ref class UiTheme abstract sealed
    {
    public:
        // Eski gul kurusu donusturucusu kapali; renkler canli kalir
        literal bool Off = true;

        // ---------------- Canli palet ----------------
        static Color Teal() { return Color::FromArgb(13, 118, 108); }       // turkuaz (varsayilan tema)
        static Color TealDeep() { return Color::FromArgb(10, 94, 86); }     // koyu turkuaz
        static Color Purple() { return Color::FromArgb(108, 92, 196); }     // mor
        static Color Blue() { return Color::FromArgb(37, 99, 235); }        // mavi
        static Color Coral() { return Color::FromArgb(226, 85, 62); }       // mercan (uyari)
        static Color Yellow() { return Color::FromArgb(245, 183, 49); }     // sari
        static Color Green() { return Color::FromArgb(22, 136, 74); }       // yesil
        static Color Ink() { return Color::FromArgb(24, 39, 71); }          // lacivert yazi
        static Color Muted() { return Color::FromArgb(107, 114, 128); }     // gri yazi
        static Color Lilac() { return Color::FromArgb(243, 241, 250); }     // cok acik lila: secili zemin
        static Color Line() { return Color::FromArgb(226, 224, 236); }      // kenar, ayirici
        static Color Cream() { return Color::FromArgb(255, 251, 244); }     // krem zemin

        // Eski isimler (diger dosyalar bunlari cagiriyor) -> canli karsiliklari
        static Color Rose() { return Teal(); }
        static Color RoseDeep() { return TealDeep(); }
        static Color RoseInk() { return Ink(); }
        static Color RoseGray() { return Muted(); }
        static Color Blush() { return Lilac(); }
        static Color Petal() { return Line(); }
        static Color Paper() { return Cream(); }
        static Color Sand() { return Yellow(); }
        static Color Plum() { return Purple(); }
        static Color Clay() { return Coral(); }

        // Iki renk arasi karisim
        static Color Mix(Color a, Color b, float t)
        {
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            return Color::FromArgb((int)(a.R + (b.R - a.R) * t), (int)(a.G + (b.G - a.G) * t), (int)(a.B + (b.B - a.B) * t));
        }

        // Goreli parlaklik (WCAG)
        static double Luminance(Color c)
        {
            cli::array<double>^ v = gcnew cli::array<double> { c.R / 255.0, c.G / 255.0, c.B / 255.0 };
            for (int i = 0; i < 3; i++)
                v[i] = (v[i] <= 0.03928) ? v[i] / 12.92 : Math::Pow((v[i] + 0.055) / 1.055, 2.4);
            return 0.2126 * v[0] + 0.7152 * v[1] + 0.0722 * v[2];
        }

        static double Contrast(Color a, Color b)
        {
            double la = Luminance(a), lb = Luminance(b);
            if (la < lb) { double t = la; la = lb; lb = t; }
            return (la + 0.05) / (lb + 0.05);
        }

        // Beyaz yazi okunmayacak kadar acik bir dolgu ise (or. sari) biraz koyulastir.
        // Turkuaz, mor, mavi, mercan, turuncu gibi canli renklere dokunmaz.
        static Color ForWhiteText(Color fill)
        {
            Color c = fill;
            for (int i = 0; i < 12 && Contrast(c, Color::White) < 2.9; i++)
                c = Mix(c, Ink(), 0.12f);
            return c;
        }

        // Dolgu uzerinde okunur yazi rengi
        static Color TextOn(Color fill)
        {
            return Contrast(fill, Color::White) >= 2.9 ? Color::White : Ink();
        }

        // Renk donusturucu kapali: rengi aynen dondurur
        static Color Map(Color c) { return c; }

        // Color::FromArgb ile ayni (eski kodla uyum icin)
        static Color Argb(int r, int g, int b) { return Color::FromArgb(r, g, b); }
        static Color Argb(int a, int r, int g, int b) { return Color::FromArgb(a, r, g, b); }
        static Color Argb(int a, Color baseColor) { return Color::FromArgb(a, baseColor); }

        // Ayni renk mi?
        static bool Same(Color c, int r, int g, int b)
        {
            return c.R == r && c.G == g && c.B == b;
        }
    };
}
