#pragma once

#include <wx/panel.h>
#include <wx/gdicmn.h>
#include <wx/string.h>
#include <wx/button.h>
#include <wx/checkbox.h>
#include <wx/textctrl.h>
#include <wx/sizer.h>
#include <wx/frame.h>

class MyFrame1 : public wxFrame
{
	protected:
		wxButton* m_b_load;
		wxButton* m_b_censor;
		wxButton* m_b_erode;
		wxCheckBox* m_cb_animation;
		wxTextCtrl* m_memo;
		wxPanel* m_panel1;

		virtual void m_b_load_click( wxCommandEvent& event ) { event.Skip(); }
		virtual void m_b_censor_click( wxCommandEvent& event ) { event.Skip(); }
		virtual void m_b_erode_click( wxCommandEvent& event ) { event.Skip(); }
		virtual void m_cb_animation_click( wxCommandEvent& event ) { event.Skip(); }

	public:
		MyFrame1( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Lab09 - FreeImage i CImg"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );
		~MyFrame1();
};
