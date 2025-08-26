// BoxDialog.cpp : implementation file
//

#include "pch.h"
#include "MFCApp.h"
#include "afxdialogex.h"
#include "BoxDialog.h"


// BoxDialog dialog

IMPLEMENT_DYNAMIC(BoxDialog, CDialogEx)

BoxDialog::BoxDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_BOX_DIALOG, pParent)
{
	color = RGB(255, 255, 255);
}

BoxDialog::~BoxDialog()
{
}

void BoxDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT1, text);
	DDX_Control(pDX, IDC_BOX_COLOR, color_button);
	if (pDX->m_bSaveAndValidate) {
		color = color_button.GetColor();
	}
	else color_button.SetColor(color);
}



BEGIN_MESSAGE_MAP(BoxDialog, CDialogEx)
END_MESSAGE_MAP()


// BoxDialog message handlers
