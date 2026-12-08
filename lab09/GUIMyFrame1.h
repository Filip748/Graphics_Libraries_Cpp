#ifndef __GUIMyFrame1__
#define __GUIMyFrame1__

#include "GUI.h"
#include <wx/image.h>
#include <wx/timer.h>

class GUIMyFrame1 : public MyFrame1
{
	protected:
		void m_b_load_click( wxCommandEvent& event );
		void m_b_censor_click( wxCommandEvent& event );
		void m_b_erode_click( wxCommandEvent& event );
		void m_cb_animation_click( wxCommandEvent& event );
	public:
		GUIMyFrame1( wxWindow* parent );

	private:
		void OnTimer( wxTimerEvent& event );
		void Draw( wxDC& dc );

		wxImage m_image;
		wxImage m_frame;
		wxTimer m_timer;
		double  m_angle;
};

#endif
