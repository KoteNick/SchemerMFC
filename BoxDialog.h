#pragma once
#include "afxdialogex.h"


// BoxDialog dialog

class BoxDialog : public CDialogEx
{
	DECLARE_DYNAMIC(BoxDialog)

public:
	BoxDialog(CWnd* pParent = nullptr);   // standard constructor
	virtual ~BoxDialog();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG1 };
#endif
protected:
	CMFCColorButton color_button;
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	DECLARE_MESSAGE_MAP()
public:
	CString text;
	COLORREF color;
};
