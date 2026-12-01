#include <cmath>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "GUIMyFrame1.h"
#include "PrepareData.cpp"

namespace {
 const int    PANEL = 500;  // rozmiar panelu
 const int    N     = 250;  // rozdzielczosc regularnej siatki
 const double R     = 2.5;  // dziedzina funkcji: [-2.5, 2.5] x [-2.5, 2.5]

 struct Point { double x, y, w; };

 // Interpolacja metoda Sheparda (wagi 1/d^2)
 double Shepard(const std::vector<Point>& pts, double x, double y)
 {
  double num = 0.0, den = 0.0;
  for (const Point& p : pts)
  {
   double dx = x - p.x, dy = y - p.y;
   double d2 = dx * dx + dy * dy;
   if (d2 < 1e-12) return p.w;
   double wk = 1.0 / d2;
   num += wk * p.w;
   den += wk;
  }
  return num / den;
 }

 // Kolor dla znormalizowanej wartosci v z zakresu [0,1]
 void ValueToColor(double v, bool color, unsigned char& r, unsigned char& g, unsigned char& b)
 {
  if (!color)
  {
   r = g = b = (unsigned char)(255.0 * v);
   return;
  }
  // niebieski -> cyjan -> zielony -> zolty -> czerwony
  double t = 4.0 * v;
  double rr, gg, bb;
  if (t < 1.0)      { rr = 0.0;     gg = t;       bb = 1.0; }
  else if (t < 2.0) { rr = 0.0;     gg = 1.0;     bb = 2.0 - t; }
  else if (t < 3.0) { rr = t - 2.0; gg = 1.0;     bb = 0.0; }
  else              { rr = 1.0;     gg = 4.0 - t; bb = 0.0; }
  r = (unsigned char)(255.0 * rr);
  g = (unsigned char)(255.0 * gg);
  b = (unsigned char)(255.0 * bb);
 }
}

GUIMyFrame1::GUIMyFrame1( wxWindow* parent )
:
MyFrame1( parent )
{
 SetSizeHints(GetSize(), GetSize());      // okno nie moze zmieniac rozmiarow

 m_panel1->SetBackgroundStyle(wxBG_STYLE_PAINT);
 m_panel1->Bind(wxEVT_PAINT, [this](wxPaintEvent&) {
  wxBufferedPaintDC dc(m_panel1);
  Draw(dc);
 });

 PrepareData(1);
}

void GUIMyFrame1::m_button1_click( wxCommandEvent& event )
{
 PrepareData(1);
 Repaint();
}

void GUIMyFrame1::m_button2_click( wxCommandEvent& event )
{
 PrepareData(2);
 Repaint();
}

void GUIMyFrame1::m_button3_click( wxCommandEvent& event )
{
 PrepareData(3);
 Repaint();
}

void GUIMyFrame1::m_button4_click( wxCommandEvent& event )
{
 PrepareData(4);
 Repaint();
}

void GUIMyFrame1::m_cb_color_click( wxCommandEvent& event )
{
 Repaint();
}

void GUIMyFrame1::m_s_rotation_onscroll( wxScrollEvent& event )
{
	m_st_rotation->SetLabel(wxString::Format("Obrot: %d stopni.",m_s_rotation->GetValue()));
 Repaint();
}

void GUIMyFrame1::m_s_tilt_onscroll( wxScrollEvent& event )
{
 Repaint();
}

void GUIMyFrame1::Repaint()
{
 m_panel1->Refresh();
}

void GUIMyFrame1::Draw(wxDC& dc)
{
 // 1. Obracamy wszystkie punkty o zadany kat alfa
 double alpha = m_s_rotation->GetValue() * M_PI / 180.0;
 double ca = cos(alpha), sa = sin(alpha);
 std::vector<Point> pts(NoPoints);
 for (int k = 0; k < NoPoints; k++)
 {
  double x = FunctionData[k][0], y = FunctionData[k][1];
  pts[k] = { x * ca - y * sa, x * sa + y * ca, FunctionData[k][2] };
 }

 // 2. Interpolujemy funkcje do regularnej siatki metoda Sheparda
 std::vector<double> grid(N * N);
 for (int j = 0; j < N; j++)
  for (int i = 0; i < N; i++)
   grid[j * N + i] = Shepard(pts, -R + 2.0 * R * i / (N - 1), -R + 2.0 * R * j / (N - 1));

 // 3. Wyznaczamy najmniejsza i najwieksza wartosc funkcji
 double fmin = grid[0], fmax = grid[0];
 for (double v : grid)
 {
  if (v < fmin) fmin = v;
  if (v > fmax) fmax = v;
 }
 double range = fmax - fmin;

 // 4. Rysujemy krajobraz metoda "voxel space"
 double theta  = (10.0 + 70.0 * m_s_tilt->GetValue() / 100.0) * M_PI / 180.0; // pochylenie
 double width  = 300.0;                 // szerokosc krajobrazu na ekranie
 double depth  = 250.0 * sin(theta);    // glebokosc krajobrazu na ekranie
 double skew   = 120.0 * sin(theta);    // przesuniecie w poziomie tylnej krawedzi
 double height = 150.0 * cos(theta);    // wysokosc odpowiadajaca zakresowi wartosci
 double x0     = (PANEL - width - skew) / 2.0;
 double yFront = (PANEL + depth + height) / 2.0;
 bool   color  = m_cb_color->IsChecked();

 wxImage img(PANEL, PANEL, false);
 unsigned char* data = img.GetData();
 memset(data, 255, PANEL * PANEL * 3);

 for (int X = 0; X < PANEL; X++)
 {
  int ybuf = -1;                        // najwyzszy dotad narysowany piksel w kolumnie
  for (int j = 0; j < N; j++)           // od przodu do tylu
  {
   double fi = (X - x0 - j * skew / (N - 1)) * (N - 1) / width;
   if (fi < 0.0 || fi > N - 1) continue;
   int i0 = (int)fi;
   int i1 = i0 < N - 1 ? i0 + 1 : i0;
   double f = fi - i0;
   double v = (1.0 - f) * grid[j * N + i0] + f * grid[j * N + i1];
   double h = range > 0.0 ? (v - fmin) / range : 0.5;

   double yBase = yFront - j * depth / (N - 1);
   int    ys    = (int)(yBase - h * height);
   if (ybuf < 0) ybuf = (int)yBase;
   if (ys >= ybuf) continue;

   unsigned char r, g, b;
   ValueToColor(h, color, r, g, b);
   for (int y = ys < 0 ? 0 : ys; y < ybuf && y < PANEL; y++)
   {
    unsigned char* p = data + (y * PANEL + X) * 3;
    p[0] = r; p[1] = g; p[2] = b;
   }
   ybuf = ys;
  }
 }

 dc.DrawBitmap(wxBitmap(img), 0, 0);
}
