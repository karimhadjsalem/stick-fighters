// MyDialog.cpp : implementation file
//

#include "resource.h"
#include "MyDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// MyDialog dialog


MyDialog::MyDialog(CWnd* pParent /*=NULL*/)
	: CDialog(MyDialog::IDD, pParent)
{
	//SetWindowPos(&this->wndTopMost,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE);
	//{{AFX_DATA_INIT(MyDialog)
	m_mapsize = -1;
	m_maptype = -1;
	m_height = 0.0;
	m_width = 0.0;
	//}}AFX_DATA_INIT
}

BOOL MyDialog::OnInitDialog()
{
    CDialog::OnInitDialog();
	maptype.SetCheck(true);
	mapsize.SetCheck(true);
	ShowWindow(SW_SHOW);

	return TRUE;
}

void MyDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MAPTYPE, maptype);
	DDX_Control(pDX, IDC_MAPSIZE, mapsize);
	//{{AFX_DATA_MAP(MyDialog)
	DDX_Radio(pDX, IDC_MAPSIZE, m_mapsize);
	DDX_Radio(pDX, IDC_MAPTYPE, m_maptype);
	DDX_Text(pDX, IDC_HEIGHT, m_height);
	DDV_MinMaxDouble(pDX, m_height, 0., 1000.);
	DDX_Text(pDX, IDC_WIDTH, m_width);
	DDV_MinMaxDouble(pDX, m_width, 0., 1000.);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(MyDialog, CDialog)
	//{{AFX_MSG_MAP(MyDialog)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// MyDialog message handlers
