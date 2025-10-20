
// ImageProView.cpp: CImageProView 클래스의 구현
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "ImagePro.h"
#endif

#include "ImageProDoc.h"
#include "ImageProView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CImageProView

IMPLEMENT_DYNCREATE(CImageProView, CScrollView)

BEGIN_MESSAGE_MAP(CImageProView, CScrollView)
	// 표준 인쇄 명령입니다.
	ON_COMMAND(ID_FILE_PRINT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CImageProView::OnFilePrintPreview)
	ON_WM_CONTEXTMENU()
	ON_WM_RBUTTONUP()
	ON_COMMAND(ID_PIXEL_ADD, &CImageProView::OnPixelAdd)
	ON_COMMAND(ID_PIXEL_SUB, &CImageProView::OnPixelSub)
	ON_COMMAND(ID_PIXEL_MUL, &CImageProView::OnPixelMul)
	ON_COMMAND(ID_PIXEL_DIV, &CImageProView::OnPixelDiv)
	ON_COMMAND(ID_BINARY, &CImageProView::OnBinary)
	ON_COMMAND(ID_EXAM1, &CImageProView::OnExam1)
	ON_COMMAND(ID_EXAM2, &CImageProView::OnExam2)
	ON_COMMAND(ID_EXAM3, &CImageProView::OnExam3)
	ON_COMMAND(ID_PIXEL_TWO_IMAGE_ADD, &CImageProView::OnPixelTwoImageAdd)
	ON_COMMAND(ID_PIXEL_TWO_IMAGE_SUB, &CImageProView::OnPixelTwoImageSub)
	ON_COMMAND(ID_PIXEL_TWO_IMAGE_MUL, &CImageProView::OnPixelTwoImageMul)
	ON_COMMAND(ID_PIXEL_TWO_IMAGE_DIV, &CImageProView::OnPixelTwoImageDiv)
	ON_COMMAND(ID_HISTO_VIEW, &CImageProView::OnHistoView)
	ON_COMMAND(ID_HISTO_STRETCHING, &CImageProView::OnHistoStretching)
	ON_COMMAND(ID_HISTO_EQ, &CImageProView::OnHistoEq)
	ON_COMMAND(ID_MIRROR_IMAGE, &CImageProView::OnMirrorImage)
	ON_COMMAND(ID_FLIP_IMAGE, &CImageProView::OnFlipImage)
	ON_COMMAND(ID_ZOOMIN_1, &CImageProView::OnZoomin1)
	ON_COMMAND(ID_NEARCOPY_INTER, &CImageProView::OnNearcopyInter)
	ON_COMMAND(ID_ZOOMIN_3, &CImageProView::OnZoomin3)
	ON_COMMAND(ID_ZOOMOUT, &CImageProView::OnZoomout)
	ON_COMMAND(ID_ROTATE, &CImageProView::OnRotate)
	ON_COMMAND(ID_BLURRING, &CImageProView::OnBlurring)
	ON_COMMAND(ID_SHARPNING, &CImageProView::OnSharpning)
	ON_COMMAND(ID_BLURRIING2, &CImageProView::OnBlurriing2)
	ON_COMMAND(ID_PRIWITT, &CImageProView::OnPriwitt)
	ON_COMMAND(ID_ROBERTS, &CImageProView::OnRoberts)
	ON_COMMAND(ID_SOBEL, &CImageProView::OnSobel)
	ON_COMMAND(ID_LAPLACIAN, &CImageProView::OnLaplacian)
	ON_COMMAND(ID_EROSION, &CImageProView::OnErosion)
	ON_COMMAND(ID_OPENING, &CImageProView::OnOpening)
	ON_COMMAND(ID_CLOSING, &CImageProView::OnClosing)
	ON_COMMAND(ID_DLIATION, &CImageProView::OnDliation)

	ON_COMMAND(ID_BLACKBN, &CImageProView::OnBlackbn)
END_MESSAGE_MAP()

// CImageProView 생성/소멸

CImageProView::CImageProView() noexcept
{
	// TODO: 여기에 생성 코드를 추가합니다.

}

CImageProView::~CImageProView()
{
}

BOOL CImageProView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	return CScrollView::PreCreateWindow(cs);
}

// CImageProView 그리기

void CImageProView::OnDraw(CDC* pDC)
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;

	// TODO: 여기에 원시 데이터에 대한 그리기 코드를 추가합니다.
	for (int y = 0; y < 256; y++)
		for (int x = 0; x < 256; x++)
			// SetPixel은 x,y가 뒤집힘
			pDC->SetPixel(x, y, RGB(pDoc->inputImg[y][x], pDoc->inputImg[y][x], pDoc->inputImg[y][x]));

	for (int y = 0; y < 256; y++)
		for (int x = 0; x < 256; x++)
			pDC->SetPixel(x, y + 300, RGB(pDoc->inputImg2[y][x], pDoc->inputImg2[y][x], pDoc->inputImg2[y][x]));

	for (int y = 0; y < 256; y++)
		for (int x = 0; x < 256; x++)
			pDC->SetPixel(x + 300, y, RGB(pDoc->resultImg[y][x], pDoc->resultImg[y][x], pDoc->resultImg[y][x]));

}

void CImageProView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: 이 뷰의 전체 크기를 계산합니다.
	sizeTotal.cx = 1024;
	sizeTotal.cy = 768;
	SetScrollSizes(MM_TEXT, sizeTotal);
}


// CImageProView 인쇄


void CImageProView::OnFilePrintPreview()
{
#ifndef SHARED_HANDLERS
	AFXPrintPreview(this);
#endif
}

BOOL CImageProView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 기본적인 준비
	return DoPreparePrinting(pInfo);
}

void CImageProView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄하기 전에 추가 초기화 작업을 추가합니다.
}

void CImageProView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 인쇄 후 정리 작업을 추가합니다.
}

void CImageProView::OnRButtonUp(UINT /* nFlags */, CPoint point)
{
	ClientToScreen(&point);
	OnContextMenu(this, point);
}

void CImageProView::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
#ifndef SHARED_HANDLERS
	theApp.GetContextMenuManager()->ShowPopupMenu(IDR_POPUP_EDIT, point.x, point.y, this, TRUE);
#endif
}


// CImageProView 진단

#ifdef _DEBUG
void CImageProView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CImageProView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CImageProDoc* CImageProView::GetDocument() const // 디버그되지 않은 버전은 인라인으로 지정됩니다.
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CImageProDoc)));
	return (CImageProDoc*)m_pDocument;
}
#endif //_DEBUG


// CImageProView 메시지 처리기

void CImageProView::OnPixelAdd()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelAdd();

	Invalidate(FALSE); // 화면이 갱신될때 변경된것만 갱신 (FALSE) , 전체 새로 갱신 (TRUE)

}

void CImageProView::OnPixelSub()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelSub();

	Invalidate(FALSE);
}

void CImageProView::OnPixelMul()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelMul();

	Invalidate(FALSE);
}

void CImageProView::OnPixelDiv()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelDiv();

	Invalidate(FALSE);
}

void CImageProView::OnBinary()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Binary();

	Invalidate(FALSE);
}

void CImageProView::OnExam1()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->onExam1();

	Invalidate(FALSE);
}

void CImageProView::OnExam2()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->onExam2();

	Invalidate(FALSE);
}

void CImageProView::OnExam3()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->onExam3();

	Invalidate(FALSE);
}

void CImageProView::OnPixelTwoImageAdd()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelTwoImageAdd();

	Invalidate(FALSE);
}

void CImageProView::OnPixelTwoImageSub()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelTwoImageSub();

	Invalidate(FALSE);
}

void CImageProView::OnPixelTwoImageMul()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelTwoImageMul();

	Invalidate(FALSE);
}

void CImageProView::OnPixelTwoImageDiv()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->PixelTwoImageDiv();

	Invalidate(FALSE);
}

void CImageProView::OnHistoView()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Histogram();

	Invalidate(FALSE);
}

void CImageProView::OnHistoStretching()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Histo_Stretch();

	Invalidate(FALSE);
}

void CImageProView::OnHistoEq()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Histo_EQ();

	Invalidate(FALSE);
}

void CImageProView::OnMirrorImage()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Mirror();

	Invalidate(FALSE);
}

void CImageProView::OnFlipImage()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Flip();

	Invalidate(FALSE);
}

void CImageProView::OnZoomin1()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->ZoomIn_1();

	Invalidate(FALSE);
}

void CImageProView::OnNearcopyInter()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->ZoomIn_2();

	Invalidate(FALSE);
}

void CImageProView::OnZoomin3()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->ZoomIn_3();

	Invalidate(FALSE);
}

void CImageProView::OnZoomout()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->ZoomOut();

	Invalidate(FALSE);
}

void CImageProView::OnRotate()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Rotate();

	Invalidate(FALSE);
}

void CImageProView::OnBlurring()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Blurriing();

	Invalidate(FALSE);
}


void CImageProView::OnBlurriing2()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Blurriing2();

	Invalidate(FALSE);
}


void CImageProView::OnSharpning()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Sharpning();

	Invalidate(FALSE);
}

void CImageProView::OnPriwitt()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Priwitt();

	Invalidate(FALSE);
}

void CImageProView::OnRoberts()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Roberts();

	Invalidate(FALSE);
}

void CImageProView::OnSobel()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Sobel();

	Invalidate(FALSE);
}

void CImageProView::OnLaplacian()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Laplacian();

	Invalidate(FALSE);
}

void CImageProView::OnErosion()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Erosion();

	Invalidate(FALSE);
}

void CImageProView::OnDliation()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Dilation();

	Invalidate(FALSE);
}

void CImageProView::OnOpening()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Opening();

	Invalidate(FALSE);
}

void CImageProView::OnClosing()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->Closing();

	Invalidate(FALSE);
}


void CImageProView::OnBlackbn()
{
	CImageProDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);

	pDoc->BlockBinary();

	Invalidate(FALSE);
}
