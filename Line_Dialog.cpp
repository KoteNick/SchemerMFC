// Line_Dialog.cpp : implementation file
//

#include "pch.h"
#include "MFCApp.h"
#include "afxdialogex.h"
#include "Line_Dialog.h"


// Line_Dialog dialog

IMPLEMENT_DYNAMIC(Line_Dialog, CDialogEx)

Line_Dialog::Line_Dialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(ID_LINE_ASK, pParent)
{

}

Line_Dialog::~Line_Dialog()
{
}

void Line_Dialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_listBox);
	if (pDX->m_bSaveAndValidate) {
		int index = m_listBox.GetCurSel();
		if (index == 0) type = 'a';
		else if (index == 1) type = 'd';
		else if (index == 2) type = 'l';
	}
}


BEGIN_MESSAGE_MAP(Line_Dialog, CDialogEx)
END_MESSAGE_MAP()


// Line_Dialog message handlers


BOOL Line_Dialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_listBox.AddString(_T("Line"));
	m_listBox.AddString(_T("Arrow"));
	m_listBox.AddString(_T("Both sided arrow"));
	m_listBox.SetCurSel(2);

	return TRUE;
}
