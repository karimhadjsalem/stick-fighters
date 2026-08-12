// PDialog.cpp : implementation file
//

#include "resource.h"
#include "PDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PDialog dialog


PDialog::PDialog(CWnd* pParent /*=NULL*/)
	: CDialog(PDialog::IDD, pParent)
{
	
	//{{AFX_DATA_INIT(PDialog)	
	//}}AFX_DATA_INIT
}

BOOL PDialog::OnInitDialog()
{
    CDialog::OnInitDialog();	
	ShowWindow(SW_SHOW);

	return TRUE;
}

void PDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	
	//{{AFX_DATA_MAP(PDialog)	
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(PDialog, CDialog)
	//{{AFX_MSG_MAP(PDialog)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PDialog message handlers
