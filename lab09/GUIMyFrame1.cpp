#include <cmath>
#include <wx/filedlg.h>
#include <wx/dcbuffer.h>
#include "GUIMyFrame1.h"
#include <FreeImage.h>
#define cimg_display 0
#include <CImg.h>

using namespace cimg_library;

namespace {
 CImg<unsigned char> ToCImg(const wxImage& img)
 {
  int w = img.GetWidth(), h = img.GetHeight();
  const unsigned char* d = img.GetData();
  CImg<unsigned char> c(w, h, 1, 3);
  for (int y = 0; y < h; ++y)
   for (int x = 0; x < w; ++x)
    for (int k = 0; k < 3; ++k)
     c(x, y, 0, k) = d[3 * (y * w + x) + k];
  return c;
 }

 template <typename T>
 wxImage ToWx(const CImg<T>& c)
 {
  int w = c.width(), h = c.height();
  wxImage img(w, h);
  unsigned char* d = img.GetData();
  for (int y = 0; y < h; ++y)
   for (int x = 0; x < w; ++x)
    for (int k = 0; k < 3; ++k)
     d[3 * (y * w + x) + k] = (unsigned char)c(x, y, 0, k);
  return img;
 }
}

GUIMyFrame1::GUIMyFrame1( wxWindow* parent )
:
MyFrame1( parent ), m_timer(this), m_angle(0.0)
{
 m_panel1->SetBackgroundStyle(wxBG_STYLE_PAINT);
 m_panel1->Bind(wxEVT_PAINT, [this](wxPaintEvent&) {
  wxBufferedPaintDC dc(m_panel1);
  Draw(dc);
 });
 m_panel1->Bind(wxEVT_SIZE, [this](wxSizeEvent& e) {
  m_panel1->Refresh();
  e.Skip();
 });
 Bind(wxEVT_TIMER, &GUIMyFrame1::OnTimer, this);
}

void GUIMyFrame1::m_b_load_click( wxCommandEvent& event )
{
 wxFileDialog dlg(this, wxT("Wybierz obrazek"), wxEmptyString, wxEmptyString,
                  wxT("JPG files (*.jpg)|*.jpg"), wxFD_OPEN | wxFD_FILE_MUST_EXIST);
 if (dlg.ShowModal() != wxID_OK) return;

 FIBITMAP* dib = FreeImage_Load(FIF_JPEG, dlg.GetPath().mb_str(), JPEG_DEFAULT);
 if (!dib) return;

 m_memo->Clear();
 FREE_IMAGE_MDMODEL models[] = { FIMD_EXIF_MAIN, FIMD_EXIF_EXIF, FIMD_EXIF_GPS,
                                 FIMD_EXIF_MAKERNOTE, FIMD_EXIF_INTEROP };
 for (FREE_IMAGE_MDMODEL model : models)
 {
  FITAG* tag = NULL;
  FIMETADATA* md = FreeImage_FindFirstMetadata(model, dib, &tag);
  if (!md) continue;
  do {
   m_memo->AppendText(wxString::FromUTF8(FreeImage_GetTagKey(tag)) + wxT(": ") +
                      wxString::FromUTF8(FreeImage_TagToString(model, tag)) + wxT("\n"));
  } while (FreeImage_FindNextMetadata(md, &tag));
  FreeImage_FindCloseMetadata(md);
 }

 FIBITMAP* dib24 = FreeImage_ConvertTo24Bits(dib);
 FreeImage_Unload(dib);
 int w = FreeImage_GetWidth(dib24), h = FreeImage_GetHeight(dib24);
 m_image.Create(w, h);
 unsigned char* d = m_image.GetData();
 for (int y = 0; y < h; ++y)
 {
  BYTE* line = FreeImage_GetScanLine(dib24, h - 1 - y);
  for (int x = 0; x < w; ++x)
  {
   d[3 * (y * w + x) + 0] = line[3 * x + FI_RGBA_RED];
   d[3 * (y * w + x) + 1] = line[3 * x + FI_RGBA_GREEN];
   d[3 * (y * w + x) + 2] = line[3 * x + FI_RGBA_BLUE];
  }
 }
 FreeImage_Unload(dib24);

 m_panel1->Refresh();
}

void GUIMyFrame1::m_b_censor_click( wxCommandEvent& event )
{
 if (!m_image.IsOk()) return;
 CImg<unsigned char> img = ToCImg(m_image);
 int w = img.width(), h = img.height();
 int x0 = (int)(0.58 * w), y0 = (int)(0.01 * h);
 int x1 = (int)(0.73 * w), y1 = (int)(0.17 * h);
 CImg<unsigned char> head = img.get_crop(x0, y0, x1, y1);
 head.blur(5.0f);
 img.draw_image(x0, y0, head);
 m_image = ToWx(img);
 m_panel1->Refresh();
}

void GUIMyFrame1::m_b_erode_click( wxCommandEvent& event )
{
 if (!m_image.IsOk()) return;
 CImg<unsigned char> img = ToCImg(m_image);
 img.erode(5);
 m_image = ToWx(img);
 m_panel1->Refresh();
}

void GUIMyFrame1::m_cb_animation_click( wxCommandEvent& event )
{
 if (m_cb_animation->IsChecked()) m_timer.Start(20);
 else m_timer.Stop();
 m_panel1->Refresh();
}

void GUIMyFrame1::OnTimer( wxTimerEvent& event )
{
 if (!m_image.IsOk()) return;
 m_angle += 0.05;

 CImg<float> img(ToCImg(m_image));
 int w = img.width(), h = img.height();
 float cx = w / 2.0f, cy = h / 2.0f, rx = w / 3.0f, ry = h / 3.0f;
 float sigma = w / 8.0f;
 const float one = 1.0f;

 CImg<float> g1(w, h, 1, 1, 0.0f), g2(w, h, 1, 1, 0.0f);
 g1.draw_gaussian(cx + rx * (float)cos(m_angle), cy + ry * (float)sin(m_angle), sigma, &one);
 g2.draw_gaussian(cx - rx * (float)cos(m_angle), cy - ry * (float)sin(m_angle), sigma, &one);

 img.mul(g1 + g2).cut(0.0f, 255.0f);
 m_frame = ToWx(img);
 m_panel1->Refresh();
}

void GUIMyFrame1::Draw( wxDC& dc )
{
 dc.SetBackground(*wxWHITE_BRUSH);
 dc.Clear();
 if (!m_image.IsOk()) return;

 const wxImage& src = (m_cb_animation->IsChecked() && m_frame.IsOk()) ? m_frame : m_image;
 wxSize s = m_panel1->GetClientSize();
 if (s.x <= 0 || s.y <= 0) return;
 dc.DrawBitmap(wxBitmap(src.Scale(s.x, s.y)), 0, 0);
}
