#pragma once
#include "afxdialogex.h"


// Line_Dialog dialog

class Line_Dialog : public CDialogEx
{
	DECLARE_DYNAMIC(Line_Dialog)

public:
	Line_Dialog(CWnd* pParent = nullptr);   // standard constructor
	virtual ~Line_Dialog();
	CListBox m_listBox;
	char type;

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = ID_LINE_ASK };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};
