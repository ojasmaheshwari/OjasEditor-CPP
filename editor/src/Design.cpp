///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-115-g11c2dec8)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "Design.h"

///////////////////////////////////////////////////////////////////////////

d_MainFrame::d_MainFrame( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	d_MenuBar = new wxMenuBar( 0 );
	d_MenuFile = new wxMenu();
	wxMenuItem* d_MenuItemNewFile;
	d_MenuItemNewFile = new wxMenuItem( d_MenuFile, wxID_ANY, wxString( _("New File") ) + wxT('\t') + wxT("CTRL+n"), wxEmptyString, wxITEM_NORMAL );
	d_MenuFile->Append( d_MenuItemNewFile );

	wxMenuItem* d_MenuItemSave;
	d_MenuItemSave = new wxMenuItem( d_MenuFile, wxID_ANY, wxString( _("Save") ) + wxT('\t') + wxT("CTRL+s"), wxEmptyString, wxITEM_NORMAL );
	d_MenuFile->Append( d_MenuItemSave );

	wxMenuItem* d_MenuItemSaveAs;
	d_MenuItemSaveAs = new wxMenuItem( d_MenuFile, wxID_ANY, wxString( _("Save As") ) + wxT('\t') + wxT("CTRL+SHIFT+s"), wxEmptyString, wxITEM_NORMAL );
	d_MenuFile->Append( d_MenuItemSaveAs );

	wxMenuItem* d_MenuItemOpen;
	d_MenuItemOpen = new wxMenuItem( d_MenuFile, wxID_ANY, wxString( _("Open") ) + wxT('\t') + wxT("CTRL+o"), wxEmptyString, wxITEM_NORMAL );
	d_MenuFile->Append( d_MenuItemOpen );

	d_MenuFile->AppendSeparator();

	wxMenuItem* d_MenuItemExit;
	d_MenuItemExit = new wxMenuItem( d_MenuFile, wxID_ANY, wxString( _("Exit") ) , wxEmptyString, wxITEM_NORMAL );
	d_MenuFile->Append( d_MenuItemExit );

	d_MenuBar->Append( d_MenuFile, _("File") );

	d_MenuView = new wxMenu();
	wxMenuItem* d_MenuItemZoomIn;
	d_MenuItemZoomIn = new wxMenuItem( d_MenuView, wxID_ANY, wxString( _("Zoom In") ) + wxT('\t') + wxT("CTRL+SHIFT+="), wxEmptyString, wxITEM_NORMAL );
	d_MenuView->Append( d_MenuItemZoomIn );

	wxMenuItem* d_MenuItemZoomOut;
	d_MenuItemZoomOut = new wxMenuItem( d_MenuView, wxID_ANY, wxString( _("Zoom Out") ) + wxT('\t') + wxT("CTRL+-"), wxEmptyString, wxITEM_NORMAL );
	d_MenuView->Append( d_MenuItemZoomOut );

	d_MenuBar->Append( d_MenuView, _("View") );

	d_MenuHelp = new wxMenu();
	wxMenuItem* d_MenuItemAbout;
	d_MenuItemAbout = new wxMenuItem( d_MenuHelp, wxID_ANY, wxString( _("About") ) , wxEmptyString, wxITEM_NORMAL );
	d_MenuHelp->Append( d_MenuItemAbout );

	d_MenuBar->Append( d_MenuHelp, _("Help") );

	this->SetMenuBar( d_MenuBar );

	d_StatusBar = this->CreateStatusBar( 1, wxSTB_SIZEGRIP, wxID_ANY );
	wxBoxSizer* bSizer2;
	bSizer2 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer3;
	bSizer3 = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* bSizer4;
	bSizer4 = new wxBoxSizer( wxVERTICAL );

	m_staticText1 = new wxStaticText( this, wxID_ANY, _("Ojas Editor"), wxDefaultPosition, wxSize( 150,40 ), 0 );
	m_staticText1->Wrap( -1 );
	m_staticText1->SetFont( wxFont( 20, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxEmptyString ) );
	m_staticText1->SetForegroundColour( wxColour( 255, 0, 251 ) );
	m_staticText1->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_WINDOW ) );

	bSizer4->Add( m_staticText1, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

	m_staticText2 = new wxStaticText( this, wxID_ANY, _("Cracked editor by a cracked programmer"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText2->Wrap( -1 );
	m_staticText2->SetFont( wxFont( wxNORMAL_FONT->GetPointSize(), wxFONTFAMILY_DEFAULT, wxFONTSTYLE_ITALIC, wxFONTWEIGHT_NORMAL, false, wxEmptyString ) );
	m_staticText2->SetForegroundColour( wxColour( 255, 0, 20 ) );

	bSizer4->Add( m_staticText2, 0, wxALL, 5 );


	bSizer3->Add( bSizer4, 1, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer2->Add( bSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5 );

	d_MainStyledEditor = new wxStyledTextCtrl( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0, wxEmptyString );
	d_MainStyledEditor->SetUseTabs( true );
	d_MainStyledEditor->SetTabWidth( 4 );
	d_MainStyledEditor->SetIndent( 4 );
	d_MainStyledEditor->SetTabIndents( true );
	d_MainStyledEditor->SetBackSpaceUnIndents( true );
	d_MainStyledEditor->SetViewEOL( false );
	d_MainStyledEditor->SetViewWhiteSpace( false );
	d_MainStyledEditor->SetMarginWidth( 2, 0 );
	d_MainStyledEditor->SetIndentationGuides( true );
	d_MainStyledEditor->SetReadOnly( false );
	d_MainStyledEditor->SetMarginType( 1, wxSTC_MARGIN_SYMBOL );
	d_MainStyledEditor->SetMarginMask( 1, wxSTC_MASK_FOLDERS );
	d_MainStyledEditor->SetMarginWidth( 1, 16);
	d_MainStyledEditor->SetMarginSensitive( 1, true );
	d_MainStyledEditor->SetProperty( wxT("fold"), wxT("1") );
	d_MainStyledEditor->SetFoldFlags( wxSTC_FOLDFLAG_LINEBEFORE_CONTRACTED | wxSTC_FOLDFLAG_LINEAFTER_CONTRACTED );
	d_MainStyledEditor->SetMarginType( 0, wxSTC_MARGIN_NUMBER );
	d_MainStyledEditor->SetMarginWidth( 0, d_MainStyledEditor->TextWidth( wxSTC_STYLE_LINENUMBER, wxT("_99999") ) );
	d_MainStyledEditor->MarkerDefine( wxSTC_MARKNUM_FOLDER, wxSTC_MARK_BOXPLUS );
	d_MainStyledEditor->MarkerSetBackground( wxSTC_MARKNUM_FOLDER, wxColour( wxT("BLACK") ) );
	d_MainStyledEditor->MarkerSetForeground( wxSTC_MARKNUM_FOLDER, wxColour( wxT("WHITE") ) );
	d_MainStyledEditor->MarkerDefine( wxSTC_MARKNUM_FOLDEROPEN, wxSTC_MARK_BOXMINUS );
	d_MainStyledEditor->MarkerSetBackground( wxSTC_MARKNUM_FOLDEROPEN, wxColour( wxT("BLACK") ) );
	d_MainStyledEditor->MarkerSetForeground( wxSTC_MARKNUM_FOLDEROPEN, wxColour( wxT("WHITE") ) );
	d_MainStyledEditor->MarkerDefine( wxSTC_MARKNUM_FOLDERSUB, wxSTC_MARK_EMPTY );
	d_MainStyledEditor->MarkerDefine( wxSTC_MARKNUM_FOLDEREND, wxSTC_MARK_BOXPLUS );
	d_MainStyledEditor->MarkerSetBackground( wxSTC_MARKNUM_FOLDEREND, wxColour( wxT("BLACK") ) );
	d_MainStyledEditor->MarkerSetForeground( wxSTC_MARKNUM_FOLDEREND, wxColour( wxT("WHITE") ) );
	d_MainStyledEditor->MarkerDefine( wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_BOXMINUS );
	d_MainStyledEditor->MarkerSetBackground( wxSTC_MARKNUM_FOLDEROPENMID, wxColour( wxT("BLACK") ) );
	d_MainStyledEditor->MarkerSetForeground( wxSTC_MARKNUM_FOLDEROPENMID, wxColour( wxT("WHITE") ) );
	d_MainStyledEditor->MarkerDefine( wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_EMPTY );
	d_MainStyledEditor->MarkerDefine( wxSTC_MARKNUM_FOLDERTAIL, wxSTC_MARK_EMPTY );
	d_MainStyledEditor->SetSelBackground( true, wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHT ) );
	d_MainStyledEditor->SetSelForeground( true, wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHTTEXT ) );
	bSizer2->Add( d_MainStyledEditor, 1, wxEXPAND | wxALL, 5 );


	this->SetSizer( bSizer2 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	d_MenuFile->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnNewFile ), this, d_MenuItemNewFile->GetId());
	d_MenuFile->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnSave ), this, d_MenuItemSave->GetId());
	d_MenuFile->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnSaveAs ), this, d_MenuItemSaveAs->GetId());
	d_MenuFile->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnOpen ), this, d_MenuItemOpen->GetId());
	d_MenuFile->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnExit ), this, d_MenuItemExit->GetId());
	d_MenuView->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnZoomIn ), this, d_MenuItemZoomIn->GetId());
	d_MenuView->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnZoomOut ), this, d_MenuItemZoomOut->GetId());
	d_MenuHelp->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( d_MainFrame::OnAbout ), this, d_MenuItemAbout->GetId());
}

d_MainFrame::~d_MainFrame()
{
}
