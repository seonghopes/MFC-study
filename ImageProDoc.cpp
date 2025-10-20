
// ImageProDoc.cpp: CImageProDoc 클래스의 구현
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS는 미리 보기, 축소판 그림 및 검색 필터 처리기를 구현하는 ATL 프로젝트에서 정의할 수 있으며
// 해당 프로젝트와 문서 코드를 공유하도록 해 줍니다.
#ifndef SHARED_HANDLERS
#include "ImagePro.h"
#endif

#include "ImageProDoc.h"

#include <propkey.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CImageProDoc

IMPLEMENT_DYNCREATE(CImageProDoc, CDocument)

BEGIN_MESSAGE_MAP(CImageProDoc, CDocument)
END_MESSAGE_MAP()


// CImageProDoc 생성/소멸

CImageProDoc::CImageProDoc() noexcept
{
	// TODO: 여기에 일회성 생성 코드를 추가합니다.

}

CImageProDoc::~CImageProDoc()
{
}

BOOL CImageProDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 여기에 재초기화 코드를 추가합니다.
	// SDI 문서는 이 문서를 다시 사용합니다.

	return TRUE;
}




// CImageProDoc serialization

void CImageProDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 여기에 저장 코드를 추가합니다.
		ar.Write(resultImg, 256 * 256);
	}
	else
	{
		// TODO: 여기에 로딩 코드를 추가합니다.
		CFile* fp = ar.GetFile();
		if (fp->GetLength() == 256 * 256) {
			ar.Read(inputImg, 256 * 256);
		}
		else {
			AfxMessageBox(L"256 x 256 크기의 파일만 사용가능합니다.");
		}
	}
}

#ifdef SHARED_HANDLERS

// 축소판 그림을 지원합니다.
void CImageProDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// 문서의 데이터를 그리려면 이 코드를 수정하십시오.
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// 검색 처리기를 지원합니다.
void CImageProDoc::InitializeSearchContent()
{
	CString strSearchContent;
	// 문서의 데이터에서 검색 콘텐츠를 설정합니다.
	// 콘텐츠 부분은 ";"로 구분되어야 합니다.

	// 예: strSearchContent = _T("point;rectangle;circle;ole object;");
	SetSearchContent(strSearchContent);
}

void CImageProDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = nullptr;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != nullptr)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CImageProDoc 진단

#ifdef _DEBUG
void CImageProDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CImageProDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CImageProDoc 명령

void CImageProDoc::PixelAdd()
{
	// TODO: 여기에 구현 코드 추가.
	int value = 0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			value = inputImg[x][y] + 40;    // 원본 이미지 +40
			if (value > 255) 
				resultImg[x][y] = 255;
			else 
				resultImg[x][y] = value;
		}
	/* 
	// 역상
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
			resultImg[x][y] = inputImg[x][y] + 100;
			*/
}

void CImageProDoc::PixelSub()
{
	int value = 0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			value = inputImg[x][y] - 40;    // 원본 이미지 - 40
			if (value < 0)
				resultImg[x][y] = 0;
			else
				resultImg[x][y] = value;
		}
}

void CImageProDoc::PixelMul()
{
	int value = 0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			value = inputImg[x][y] * 1.5;    // 원본 이미지 *1.5 (배율 보통 1 ~ 1.5)
			                                 // 정수 = 정수 * 실수  (정수*실수 는 실수이므로 실수를 정수변수에 담아서 소수점이짤린다)
			if (value > 255)
				resultImg[x][y] = 255;
			else
				resultImg[x][y] = value;
		}
}

void CImageProDoc::PixelDiv()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
			resultImg[x][y] = inputImg[x][y] / 1.5;  
}

void CImageProDoc::Binary()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++) 
		{
			if (inputImg[x][y] < 127) // 127 은 T (Threshold) 
									  // 부등호 방향 반대로 하면 검정 흰색 반전
				resultImg[x][y] = 0;
			else
				resultImg[x][y] = 255;
		}
}

void CImageProDoc::onExam1()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++) 
			resultImg[x][y] = inputImg[x][y];


	for (int x = 20; x < 50; x++)
		for (int y = 58; y < 192; y++)
			resultImg[x + 30][y] = inputImg[x][y];
		
}



void CImageProDoc::onExam2()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
			resultImg[x][y] = inputImg[x][y];


	for (int x = 20; x < 50; x++)                 
		for (int y = 58; y < 192; y++)           // 뒤집을 때는 중심점을 기준으로 뒤집어야함.
												 // 영역 20~49의 중간값은 (20+49)/2 = 34.5
			                                     // 이동 후 영역 50~79의 중간값은 (50+79)/2 = 64.5  
			resultImg[99 - x][y] = inputImg[x][y];          // 즉, 99
}

void CImageProDoc::onExam3()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
			resultImg[x][y] = inputImg[x][y];

	for (int x = 10; x < 65; x++)
		for (int y = 55; y < 197; y++)
			resultImg[x][y] = 255;

	for (int x = 15; x < 60; x++)
		for (int y = 60; y < 192; y++)
			resultImg[x][y] = inputImg[x][y];

}

void CImageProDoc::LoadTwoImages()
{
	CFile file;					    //  CFile 객체선언
	CFileDialog dlg(TRUE);          // 파일 선택 대화상자 객체선언 
						            // TRUE : 파일열기 , FALSE : 파일저장
	
	AfxMessageBox(L"첫 번째 영상파일을 선택하세요..");

	if (dlg.DoModal() == IDOK)      // 파일 선택 대화상자에서 '열기' 버튼을 눌렀을 때 (즉, 정상적으로 파일을 선택했을 때)
	{ 
		file.Open(dlg.GetPathName(), CFile::modeRead);
		file.Read(inputImg, 256 * 256);
		file.Close();
	}

	AfxMessageBox(L"두 번째 영상파일을 선택하세요.");

	if (dlg.DoModal() == IDOK) {
		file.Open(dlg.GetPathName(), CFile::modeRead);
		file.Read(inputImg2, 256 * 256);
		file.Close();
	}	
}

void CImageProDoc::PixelTwoImageAdd()
{
	LoadTwoImages();

	int data = 0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			data = inputImg[x][y] + inputImg2[x][y];
			
			if (data > 255)
				resultImg[x][y] = 255;
			else
				resultImg[x][y] = data;
		}

}

void CImageProDoc::PixelTwoImageSub()
{
	LoadTwoImages();

	int data = 0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			data = inputImg[x][y] - inputImg2[x][y];

			if (data < 0)
				resultImg[x][y] = 0;
			else
				resultImg[x][y] = data;
		}
}

void CImageProDoc::PixelTwoImageMul()
{
	LoadTwoImages();

	int data = 0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			data = inputImg[x][y] | inputImg2[x][y];

			if (data > 255)
				resultImg[x][y] = 255;
			else
				resultImg[x][y] = data;
		}
}

void CImageProDoc::PixelTwoImageDiv()
{
	LoadTwoImages();

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			if (inputImg2[x][y] == 0)
				resultImg[x][y] = inputImg[x][y];

			else
			{
				resultImg[x][y]	 = inputImg[x][y] / inputImg2[x][y];
			}
		}
}

void CImageProDoc::Histogram()
{
	int histo[256]; // 밝기 값 카운팅 (인덱스가 밝기값)
	int k = 0;

	// 1. 초기화
	for (int z = 0; z < 256; z++)
		histo[z] = 0;

	// 2. 카운팅
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++) {
			k = inputImg[x][y];
			histo[k] = histo[k] + 1;
		}

	// 3. 스케일링 (최대 255로 제한)
	for (int x = 0; x < 256; x++) {
		histo[x] = histo[x] / 5;
		if (histo[x] > 255)
			histo[x] = 255;
	}

	// 4. resultImg 초기화 (배경을 검은색으로)
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
			resultImg[x][y] = 255;

	// 5. 히스토그램 그리기
	for (int x = 0; x < 256; x++) {
		for (int y = 0; y < histo[x]; y++) {
			int row = 255 - y;          // 위에서부터 내려옴
			resultImg[row][x] = 0;
		}
	}
}



void CImageProDoc::Histo_Stretch()
{
	int k, min = 0, MAX = 0;
	int histo[256];

	for (int z = 0; z < 256; z++)
		histo[z] = 0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			k = inputImg[x][y];
			histo[k] = histo[k] + 1;
		}

	for (int z = 0; z < 256; z++)
	{
		if (histo[z])
		{
			min = z;
			break;
		}
	}

	for (int z = 255; z >= 0; z--)
	{
		if (histo[z]) 
		{
			MAX = z;
			break;
		}
			
	}

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			// 정수 연산 조심 0.12313 => 0
			resultImg[x][y] = ((inputImg[x][y] - min) * 255) / (MAX - min);
		}
}

void CImageProDoc::Histo_EQ()
{
	int histo[256]; // 밝기 값 카운팅 (인덱스가 밝기값)
	int sum[256];
	int n[256];
	int k = 0;
	int m = 0;
	int sum1 = 0;

	for (int z = 0; z < 256; z++)
	{
		histo[z] = 0;
		sum[z] = 0;
		n[z] = 0;
	}

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++) 
		{
			k = inputImg[x][y];
			histo[k] = histo[k] + 1;
		}

	for (int i = 0; i < 256; i++)
	{
		sum1 = sum1 + histo[i];
		sum[i] = sum1;
	}

	/*for (int i = 0; i < 256; i++)
		n[i] = (int)((sum[i] / 65536.0) * 255);

	for (int x = 0; x < 256; x++) {
		for (int y = 0; y < 256; y++) {
			resultImg[x][y] = n[inputImg[x][y]];;
		}
	}*/

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++) 
		{
			m = inputImg[x][y];
			resultImg[x][y] = unsigned char((sum[m] * 255) / (256 * 256));
		}

}

void CImageProDoc::Mirror()
{
	for(int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			resultImg[x][255 - y] = inputImg[x][y];
		}
}

void CImageProDoc::Flip()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			resultImg[255-x][y] = inputImg[x][y];
		}
}

void CImageProDoc::ZoomIn_1()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			resultImg[x * 2][y * 2] = inputImg[x][y];
			
		}

}

void CImageProDoc::ZoomIn_2()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			resultImg[x * 2][y * 2] = inputImg[x][y];
			resultImg[x * 2][y * 2 + 1] = inputImg[x][y];
			resultImg[x * 2 + 1][y * 2] = inputImg[x][y];
			resultImg[x * 2 + 1][y * 2 + 1] = inputImg[x][y];
		}
}

void CImageProDoc::ZoomIn_3()
{
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			resultImg[x * 2][y * 2] = inputImg[x][y];
		}

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			resultImg[x * 2][y * 2 + 1] = unsigned char ((resultImg[x * 2][y * 2] + resultImg[x * 2][y * 2 + 2]) / 2);
		}
	
	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 512; y++)
		{
			resultImg[x * 2 + 1][y] = unsigned char((resultImg[x * 2][y] + resultImg[x * 2 + 2][y]) / 2);
		}

}

void CImageProDoc::ZoomOut()
{
	/*for (int x = 0; x < 128; x++)
		for (int y = 0; y < 128; y++)
		{
			resultImg[x][y] = inputImg[x*2][y*2];
		}*/

	for (int x = 0; x < 256; x+=2)
		for (int y = 0; y < 256; y+=2)
		{
			resultImg[x/2][y/2] = inputImg[x][y];
		}
}


void CImageProDoc::Rotate()
{
	double x1 = 0;
	double y1 = 0;
	double pi = 3.141592;
	int deg = 45;

	double rad = deg * pi / 180.0;

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			x1 = ((y - 127) * sin(rad)) + ((x - 127) * cos(rad)) + 127;
			y1 = ((y - 127) * cos(rad)) + (- 1 * (x - 127) * sin(rad)) + 127;

			if (x1 >= 0 && x1 < 256 && y1 >= 0 && y1 < 256)
				resultImg[x][y] = inputImg[(int)x1][(int)y1];
			else
				resultImg[x][y] = 0;
		}	
}

void CImageProDoc::Blurriing()
{
	int sum1 = 0;

	int Mask1[3][3] = { 1, 1, 1,
					   1, 1, 1,
					   1, 1, 1 };


	for (int i = 0; i < 256; i++)
		for (int j = 0; j < 256; j++)
			resultImg[i][j] = 0;

	for (int row = 0; row < 254; row++)
	{
		for (int column = 0; column < 254; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					sum1 += inputImg[row + x][column + y] * Mask1[x][y] / 9;
				}
			}
			resultImg[row + 1][column + 1] = (unsigned char)sum1;
			sum1 = 0;

		}
	}
}

void CImageProDoc::Blurriing2()
{
	int sum2 = 0;

	int Mask2[5][5] = { 1, 1, 1, 1, 1,
						1, 1, 1, 1, 1,
						1, 1, 1, 1, 1,
						1, 1, 1, 1, 1,
						1, 1, 1, 1, 1, };

	for (int row = 0; row < 252; row++)
	{
		for (int column = 0; column < 252; column++)
		{
			for (int x = 0; x < 5; x++)
			{
				for (int y = 0; y < 5; y++)
				{
					sum2 += inputImg[row + x][column + y] * Mask2[x][y] / 25;
				}
			}
			inputImg2[row + 2][column + 2] = (unsigned char)sum2;
			sum2 = 0;
		}
	}
}

void CImageProDoc::Sharpning()
{
	int sum1 = 0;
	int sum2 = 0;

	int Mask1[3][3] = { 0, -1, 0,
					   -1, 5, -1,
					   0, -1, 0 };

	int Mask2[3][3] = { -1, -1, -1,
						-1, 9, -1,
						-1, -1, -1 };

	for (int row = 0; row < 255; row++)
	{
		for (int column = 0; column < 255; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					sum1 += inputImg[row + x][column + y] * Mask1[x][y];
				}
			}

			if (sum1 > 255) sum1 = 255;
			if (sum1 < 0) sum1 = 0;
			
			resultImg[row + 1][column + 1] = sum1;
			sum1 = 0;


			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					sum2 += inputImg[row + x][column + y] * Mask2[x][y];
				}
			}
			if (sum2 > 255) sum2 = 255;
			if (sum2 < 0) sum2 = 0;

			inputImg2[row + 1][column + 1] = sum2;
			sum2 = 0;

		}
	}
}



void CImageProDoc::Priwitt()
{
	int sum = 0;
	int centerValue1 = 0;
	int centerValue2 = 0;


	int Mask1[3][3] = { -1, -1, -1,
						0, 0, 0,
					    1, 1, 1 };

	int Mask2[3][3] = { 1, 0, -1,
					    1, 0, -1,
					    1, 0, -1 };


	for (int row = 0; row < 255; row++)
		for (int column = 0; column < 255; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					centerValue1 += inputImg[row + x][column + y] * Mask1[x][y];
					centerValue2 += inputImg[row + x][column + y] * Mask2[x][y];
				}
			}

			sum = abs(centerValue1) + abs(centerValue2);
			// sqrt(centerValue1 ^ 2 + centerValue2 ^ 2)

			if (sum > 255) sum = 255;

			resultImg[row + 1][column + 1] = sum;
			centerValue1 = 0;
			centerValue2 = 0;
		}

}

void CImageProDoc::Roberts()
{
	int sum = 0;
	int centerValue1 = 0;
	int centerValue2 = 0;


	int Mask1[3][3] = { -1, 0, 0,
						 0, 1, 0,
					     0, 0, 0 };

	int Mask2[3][3] = { 0, 0, -1,
					    0, 1, 0,
					    0, 0, 0 };


	for (int row = 0; row < 255; row++)
		for (int column = 0; column < 255; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					centerValue1 += inputImg[row + x][column + y] * Mask1[x][y];
					centerValue2 += inputImg[row + x][column + y] * Mask2[x][y];
				}
			}

			sum = abs(centerValue1) + abs(centerValue2);
			// sqrt(centerValue1 ^ 2 + centerValue2 ^ 2)

			if (sum > 255) sum = 255;

			resultImg[row + 1][column + 1] = sum;
			centerValue1 = 0;
			centerValue2 = 0;
		}
}

void CImageProDoc::Sobel()
{
	int sum = 0;
	int centerValue1 = 0;
	int centerValue2 = 0;


	int Mask1[3][3] = { -1, -2, -1,
						0, 0, 0,
						1, 2, 1 };

	int Mask2[3][3] = { 1, 0, -1,
					    2, 0, -2,
					    1, 0, -1 };


	for (int row = 0; row < 255; row++)
		for (int column = 0; column < 255; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					centerValue1 += inputImg[row + x][column + y] * Mask1[x][y];
					centerValue2 += inputImg[row + x][column + y] * Mask2[x][y];
				}
			}

			sum = abs(centerValue1) + abs(centerValue2);
			// sqrt(centerValue1 ^ 2 + centerValue2 ^ 2)

			if (sum > 255) sum = 255;

			resultImg[row + 1][column + 1] = sum;
			centerValue1 = 0;
			centerValue2 = 0;
		}
}

// 2차미분연산자 두방향을 한번에 계산
void CImageProDoc::Laplacian()
{
	int sum = 0;
	int centerValue = 0;


	int Mask[3][3] = { -1, -1, -1,
					   -1, 8, -1,
					   -1, -1, -1 };


	for (int row = 0; row < 255; row++)
		for (int column = 0; column < 255; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					centerValue += inputImg[row + x][column + y] * Mask[x][y];
				}
			}

			sum = abs(centerValue);
			// sqrt(centerValue1 ^ 2 + centerValue2 ^ 2)

			if (sum > 255) sum = 255;

			resultImg[row + 1][column + 1] = sum;
			centerValue = 0;
			sum = 0;
		}
}


void CImageProDoc::Erosion()
{
	int min = -1;
	int inputScale = 0;

	for (int row = 0; row < 255; row++)
	{
		for (int column = 0; column < 255; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					inputScale = inputImg[row + x][column + y];

					if (min == -1)
						min = inputScale;

					if (min > inputScale)
						min = inputScale;

				}
			}

			resultImg[row + 1][column + 1] = min;
			min = -1;
		}
	}
}

//void CImageProDoc::Erosion()
//{
//	int sum = 0;
//	unsigned char temp[3][3] = { 0,0,0,0,0,0,0,0,0 };
//	unsigned char mask[3][3] = { 255,255,255,255,255,255,255,255,255 };
//
//
//	for (int row = 0; row < 255; row++)
//	{
//		for (int column = 0; column < 255; column++)
//		{
//			for (int x = 0; x < 3; x++)
//			{
//				for (int y = 0; y < 3; y++)
//				{
//					temp[x][y] = inputImg[row + x][column + y];
//				}
//			}
//
//			for (int i = 0; i < 3; i++)
//			{
//				for (int j = 0; j < 3; j++)
//				{
//					if (temp[i][j] == mask[i][j])
//						sum++;
//				}
//			}
//			if (sum == 9)
//				resultImg[row + 1][column + 1] = 255;
//			else
//				resultImg[row + 1][column + 1] = 0;
//
//			sum = 0;
//
//		}
//	}
//}

void CImageProDoc::Dilation()
{
	int max = -1;
	int inputScale = 0;

	for (int row = 0; row < 255; row++)
	{
		for (int column = 0; column < 255; column++)
		{
			for (int x = 0; x < 3; x++)
			{
				for (int y = 0; y < 3; y++)
				{
					inputScale = inputImg[row + x][column + y];

					if (max == -1)
						max = inputScale;

					if (max < inputScale)
						max = inputScale;

				}
			}

			resultImg[row + 1][column + 1] = max;
			max = -1;
		}
	}
}

//void CImageProDoc::Dilation()
//{
//	int sum = 0;
//	unsigned char temp[3][3] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//	unsigned char mask[3][3] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
//
//
//	for (int row = 0; row < 255; row++)
//	{
//		for (int column = 0; column < 255; column++)
//		{
//			for (int x = 0; x < 3; x++)
//			{
//				for (int y = 0; y < 3; y++)
//				{
//					temp[x][y] = inputImg[row + x][column + y];
//				}
//			}
//
//			for (int i = 0; i < 3; i++)
//			{
//				for (int j = 0; j < 3; j++)
//				{
//					if (temp[i][j] == mask[i][j])
//						sum++;
//				}
//			}
//			if (sum == 9)
//				resultImg[row + 1][column + 1] = 0;
//			else
//				resultImg[row + 1][column + 1] = 255;
//
//			sum = 0;
//		}
//	}
//}


void CImageProDoc::Opening()
{
	Erosion();

	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			inputImg[x][y] = resultImg[x][y];
		}

	Dilation();
}

void CImageProDoc::Closing()
{
	Dilation();


	for (int x = 0; x < 256; x++)
		for (int y = 0; y < 256; y++)
		{
			inputImg[x][y] = resultImg[x][y];
		}

	Erosion();
}


void CImageProDoc::BlockBinary()
{
	int result = 0; int sum = 0;
	for (int row = 0; row < 247; row++)
	{
		for (int column = 0; column < 247; column++)
		{
			for (int y = 0; y < 9; y++) 
			{
				for (int x = 0; x < 9; x++)
				{
					sum += inputImg[row + y][column + x];
				}
			}
			result = sum / 81;
			sum = 0;
			if (inputImg[row + 4][column + 4] > result)
			{
				inputImg2[row + 4][column + 4] = 255;
			}
			else
				inputImg2[row + 4][column + 4] = 0;
			result = 0;
		}
	}
}
