
// MFCAppView.cpp : implementation of the CMFCAppView class
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS can be defined in an ATL project implementing preview, thumbnail
// and search filter handlers and allows sharing of document code with that project.
#ifndef SHARED_HANDLERS
#include "MFCApp.h"
#include "BoxDialog.h"
#include "Line_Dialog.h"
#endif

#include "MFCAppDoc.h"
#include "MFCAppView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CMFCAppView

IMPLEMENT_DYNCREATE(CMFCAppView, CScrollView)

BEGIN_MESSAGE_MAP(CMFCAppView, CScrollView)
	// Standard printing commands
	ON_COMMAND(ID_FILE_PRINT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CScrollView::OnFilePrintPreview)
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONDBLCLK()
END_MESSAGE_MAP()

// CMFCAppView construction/destruction

CMFCAppView::CMFCAppView() noexcept
{
	// TODO: add construction code here
}

CMFCAppView::~CMFCAppView()
{
}

BOOL CMFCAppView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CScrollView::PreCreateWindow(cs);
}

// CMFCAppView drawing

void CMFCAppView::OnDraw(CDC* pDC)
{
	CFont font;
	font.CreatePointFont(140, L"Arial");
	pDC->SelectObject(&font);
	CMFCAppDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	for (box* b : con.boxes) {
		b->draw(pDC);
	}
	for (Line* l : con.lines) {
		l->draw(pDC);
	}
}

void CMFCAppView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: calculate the total size of this view
	sizeTotal.cx = sizeTotal.cy = 100;
	SetScrollSizes(MM_TEXT, sizeTotal);
}

CSize CMFCAppView::GetMultilineTextExtent(CDC* pDC, const CString& strText)
{
	if (!pDC || strText.IsEmpty())
		return CSize(0, 0);

	CString line;
	int maxWidth = 0;
	int totalHeight = 0;

	int pos = 0;
	while ((line = strText.Tokenize(_T("\r\n"), pos)) != _T(""))
	{
		CSize size = pDC->GetTextExtent(line);

		if (size.cx > maxWidth)
			maxWidth = size.cx;
		totalHeight += size.cy;
	}
	return CSize(maxWidth, totalHeight);
}

// CMFCAppView printing

BOOL CMFCAppView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// default preparation
	return DoPreparePrinting(pInfo);
}

void CMFCAppView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add extra initialization before printing
}

void CMFCAppView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: add cleanup after printing
}


// CMFCAppView diagnostics

#ifdef _DEBUG
void CMFCAppView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CMFCAppView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CMFCAppDoc* CMFCAppView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CMFCAppDoc)));
	return (CMFCAppDoc*)m_pDocument;
}
#endif //_DEBUG


// CMFCAppView message handlers


void CMFCAppView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	BoxDialog dial;
	box* b = con.find_box(point);
	if (b != nullptr) {
		dial.text = b->text;
		dial.color = b->color;
	}
	if (dial.DoModal() == IDOK) {
		if (b != nullptr) {
			for (box* b : con.chb.chosen) {
				con.exec(new BoxChangeCommand(b, dial.color, dial.text));
			}
		}
		else {
			BoxCreateCommand* com = new BoxCreateCommand(point, dial.color, dial.text);
			con.exec(com);
		}
	}

	Invalidate();
	CScrollView::OnLButtonDblClk(nFlags, point);
}


void CMFCAppView::OnLButtonDown(UINT nFlags, CPoint point)
{
	box* b = con.find_box(point);
	if (b != nullptr) {
		b->choose(&con.chb);
	}
	else {
		con.chb.unchoose();
	}
	Invalidate();
	CScrollView::OnLButtonDown(nFlags, point);
}


void CMFCAppView::OnLButtonUp(UINT nFlags, CPoint point)
{
	CScrollView::OnLButtonUp(nFlags, point);
}


void CMFCAppView::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (con.chb.chosen.size()>0) {
		int i = 0;
		box* end = con.find_box(point);
		if (end != nullptr) {
			Line_Dialog dial;
			if (dial.DoModal() == IDOK) {
				for (box* b : con.chb.chosen) {
					if (end != b) {
						con.exec(new LineCreateCommand(b, end, dial.type));
					}
				}
			}
		}
		Invalidate();
	}
	CScrollView::OnRButtonDown(nFlags, point);
}


void CMFCAppView::OnRButtonDblClk(UINT nFlags, CPoint point)
{
	if (!con.chb.chosen.empty()) {
		/*box* first = con.chb.chosen.front();
		CPoint rel(first->origin.x - point.x, first->origin.y - point.y);*/
		for (box* b : con.chb.chosen) {
			con.exec(new BoxMoveCommand(point, b));
			//con.exec(new BoxRelativeMoveCommand(rel, b));
		}
	}
	Invalidate();

	CScrollView::OnRButtonDblClk(nFlags, point);
}
