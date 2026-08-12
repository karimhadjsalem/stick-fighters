// MyDialog11.cpp : implementation file
//

#include <afxwin.h>
#include <afxext.h>
#include "mapeditor.h"
#include "MyDialog11.h"
#include "resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// MyDialog1 dialog


MyDialog1::MyDialog1(CWnd* pParent /*=NULL*/)
	: CDialog(MyDialog1::IDD, pParent)
{
	m_playertype = -1;
	m_playerweight = -1;
	m_playerai = -1;


	//{{AFX_DATA_INIT(MyDialog1)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

BOOL MyDialog1::OnInitDialog()
{
    CDialog::OnInitDialog();
	playertype.SetCheck(true);
	playerweight.SetCheck(true);
	playerai.SetCheck(true);
	ShowWindow(SW_SHOW);

	return TRUE;
}


void MyDialog1::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PLAYERTYPE, playertype);
	DDX_Control(pDX, IDC_PLAYERATTRIBUTES, playerweight);
	DDX_Control(pDX, IDC_AI_LEVEL, playerai);
	//{{AFX_DATA_MAP(MyDialog1)
		// NOTE: the ClassWizard will add DDX and DDV calls here
		DDX_Radio(pDX, IDC_PLAYERTYPE, m_playertype);
		DDX_Radio(pDX, IDC_PLAYERATTRIBUTES, m_playerweight);
		DDX_Radio(pDX, IDC_AI_LEVEL, m_playerai);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(MyDialog1, CDialog)
	//{{AFX_MSG_MAP(MyDialog1)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// MyDialog1 message handlers
