#include "GUI.h"

MyFrame1::MyFrame1( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	wxBoxSizer* bSizer1 = new wxBoxSizer( wxHORIZONTAL );
	wxBoxSizer* bSizer2 = new wxBoxSizer( wxVERTICAL );

	m_b_load = new wxButton( this, wxID_ANY, wxT("Wczytaj obrazek"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_b_load, 0, wxALL|wxEXPAND, 5 );

	m_b_censor = new wxButton( this, wxID_ANY, wxT("Cenzura"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_b_censor, 0, wxALL|wxEXPAND, 5 );

	m_b_erode = new wxButton( this, wxID_ANY, wxT("Erode"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_b_erode, 0, wxALL|wxEXPAND, 5 );

	m_cb_animation = new wxCheckBox( this, wxID_ANY, wxT("Animacja"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_cb_animation, 0, wxALL, 5 );

	m_memo = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize( 250,-1 ), wxTE_MULTILINE|wxTE_READONLY );
	bSizer2->Add( m_memo, 1, wxALL|wxEXPAND, 5 );

	bSizer1->Add( bSizer2, 0, wxEXPAND, 5 );

	m_panel1 = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxSize( 800,533 ), wxTAB_TRAVERSAL );
	bSizer1->Add( m_panel1, 1, wxEXPAND, 5 );

	this->SetSizer( bSizer1 );
	this->Layout();
	bSizer1->Fit( this );
	this->Centre( wxBOTH );

	m_b_load->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::m_b_load_click ), NULL, this );
	m_b_censor->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::m_b_censor_click ), NULL, this );
	m_b_erode->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::m_b_erode_click ), NULL, this );
	m_cb_animation->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( MyFrame1::m_cb_animation_click ), NULL, this );
}

MyFrame1::~MyFrame1()
{
	m_b_load->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::m_b_load_click ), NULL, this );
	m_b_censor->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::m_b_censor_click ), NULL, this );
	m_b_erode->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyFrame1::m_b_erode_click ), NULL, this );
	m_cb_animation->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( MyFrame1::m_cb_animation_click ), NULL, this );
}
