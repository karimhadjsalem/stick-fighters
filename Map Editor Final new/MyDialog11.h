#if !defined(AFX_MYDIALOG11_H__DA8438DE_CBD7_448E_9094_1930DB1CCB1E__INCLUDED_)
#define AFX_MYDIALOG11_H__DA8438DE_CBD7_448E_9094_1930DB1CCB1E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MyDialog11.h : header file
//
#include <afxwin.h>

/////////////////////////////////////////////////////////////////////////////
// MyDialog1 dialog

class MyDialog1 : public CDialog
{
// Construction
public:
	MyDialog1(CWnd* pParent = NULL);   // standard constructor
	BOOL OnInitDialog();
	CButton playertype, playerweight, playerai;

// Dialog Data
	//{{AFX_DATA(MyDialog1)
	enum { IDD = 105 };
	int m_playertype;
	int m_playerweight;
	int m_playerai;
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(MyDialog1)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(MyDialog1)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MYDIALOG11_H__DA8438DE_CBD7_448E_9094_1930DB1CCB1E__INCLUDED_)
