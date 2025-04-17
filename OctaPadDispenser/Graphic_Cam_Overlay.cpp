// Graphic_Cam_Overlay.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Graphic_Cam_Overlay.h"


// CGraphic_Cam_Overlay

IMPLEMENT_DYNAMIC(CGraphic_Cam_Overlay, CWnd)

CGraphic_Cam_Overlay::CGraphic_Cam_Overlay()
{

	Pen_black = new CPen;
	Pen_white = new CPen;
	Pen_glay = new CPen;
	Pen_green = new CPen;
	Pen_red1 = new CPen;
	Pen_red2= new CPen;
	Pen_red3= new CPen;
	Pen_blue1 = new CPen;
	Pen_blue2 = new CPen;
	Pen_blue3 = new CPen;
	Pen_black->CreatePen(PS_SOLID, 1, BLACK);
	Pen_white->CreatePen(PS_SOLID, 1, WHITE);
	Pen_glay->CreatePen(PS_SOLID, 1, LIGHTGRAY);
	Pen_green->CreatePen(PS_SOLID, 1, LIGHTGREEN);
	Pen_red1->CreatePen(PS_SOLID, 1, RED);
	Pen_red2->CreatePen(PS_SOLID, 1, MIDRED);
	Pen_red3->CreatePen(PS_SOLID, 2, LIGHTRED);//WHITERED);
	Pen_blue1->CreatePen(PS_SOLID, 1, BLUE);
	Pen_blue2->CreatePen(PS_SOLID, 1, MIDBLUE);
	Pen_blue3->CreatePen(PS_SOLID, 2, LIGHTBLUE);

	Brush_Black = new CBrush;
	Brush_Red = new CBrush;
	Brush_LightRed = new CBrush;
	Brush_LightBlue = new CBrush;
	Brush_white = new CBrush;
	Brush_whitegray = new CBrush;
	Brush_lightgray = new CBrush;
	Brush_Green = new CBrush;
	Brush_LightGreen = new CBrush;

	Brush_Black->CreateSolidBrush(BLACK);
	Brush_Red->CreateSolidBrush(RED);
	Brush_LightRed->CreateSolidBrush(WHITERED);
	Brush_LightBlue->CreateSolidBrush(LIGHTBLUE);
	Brush_white->CreateSolidBrush(WHITE);
	Brush_whitegray->CreateSolidBrush(WHITEGRAY);
	Brush_lightgray->CreateSolidBrush(LIGHTGRAY);
	Brush_Green->CreateSolidBrush(GREEN);
	Brush_LightGreen->CreateSolidBrush(LIGHTGREEN);

	m_InputData.m_iDrawMode = DRAW_MODE_LASER;
	m_InputData.FOV_WIDTH = 13.000;
	m_InputData.FOV_HEIGHT = 10.000;

	m_bNowPainting = FALSE;
}

CGraphic_Cam_Overlay::~CGraphic_Cam_Overlay()
{
	Pen_black->DeleteObject();
	Pen_white->DeleteObject();
	Pen_glay->DeleteObject();
	Pen_green->DeleteObject();
	Pen_red1->DeleteObject();
	Pen_red2->DeleteObject();
	Pen_red3->DeleteObject();
	Pen_blue1->DeleteObject();
	Pen_blue2->DeleteObject();
	Pen_blue3->DeleteObject();
	delete Pen_black;
	delete Pen_white;
	delete Pen_glay;
	delete Pen_green;
	delete Pen_red1;
	delete Pen_red2;
	delete Pen_red3;
	delete Pen_blue1;
	delete Pen_blue2;
	delete Pen_blue3;

	Brush_Black->DeleteObject();
	Brush_Red->DeleteObject();
	Brush_LightRed->DeleteObject();
	Brush_LightBlue->DeleteObject();
	Brush_white->DeleteObject();
	Brush_whitegray->DeleteObject();
	Brush_lightgray->DeleteObject();
	Brush_Green->DeleteObject();
	Brush_LightGreen->DeleteObject();
	delete Brush_Black;
	delete Brush_Red;
	delete Brush_LightRed;
	delete Brush_LightBlue;
	delete Brush_Green;
	delete Brush_LightGreen;
	delete Brush_white;
	delete Brush_whitegray;
	delete Brush_lightgray;
}


BEGIN_MESSAGE_MAP(CGraphic_Cam_Overlay, CWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()



void CGraphic_Cam_Overlay::InitPreview()
{
	GetClientRect(CurrRect1);
	CClientDC ScreenDC(this);//전체 스크린 DC를 얻는다.
	memDC_Buffer.CreateCompatibleDC(&ScreenDC);// ScreenDC); //전체 스크린 DC와 호환되는 DC 를 만든다   
	Bitmap_Buffer.CreateCompatibleBitmap(&ScreenDC, CurrRect1.Width(), CurrRect1.Height());   //스크린 DC와 호환되는 비트맵을 만든다.
	//CBitmap* pOldBitmap = 
	memDC_Buffer.SelectObject(&Bitmap_Buffer); // 비트맵 DC를 선택한다.
	return;
}

void CGraphic_Cam_Overlay::UpdateBuffer()
{
	if( TRUE ) // g_pUserData->m_TesterTeach.Process_teach.Spare_2 == 1)
	{
		EnterCriticalSection(critical_Updating);

		if (memDC_Buffer.m_hDC == NULL) 
		{		
			InitPreview();	
		}

		DrawLaserPoint(&memDC_Buffer);

		LeaveCriticalSection(critical_Updating);
	}

	Invalidate(FALSE);
	return;
}

void CGraphic_Cam_Overlay::DrawLaserPoint(CDC *pDc)
{
	int nDcNo;
	CRect rect;
	CRect CurrRect1;

	nDcNo = pDc->SaveDC();

	GetClientRect(CurrRect1);

	//int i, j;

	WIDTH_RATIO = CurrRect1.Width()/m_InputData.FOV_WIDTH;
	HEIGHT_RATIO = CurrRect1.Height()/m_InputData.FOV_HEIGHT;

	pDc->SetViewportOrg((int)((CurrRect1.left+CurrRect1.right)/2), (int)((CurrRect1.top+(CurrRect1.Height()*(m_InputData.FOV_HEIGHT))/2)));// - ClientRect.bottom); //CurrRect.right/2, CurrRect.top/2); //ClientRect.left, ClientRect.bottom);
	pDc->DPtoLP((PPOINT)&CurrRect1, 2);
	pDc->SetWindowOrg(  (int)((CurrRect1.left+CurrRect1.right)/2), (int)((CurrRect1.top+(CurrRect1.Height()*(m_InputData.FOV_HEIGHT))/2)));

	pDc->SetMapMode(MM_ISOTROPIC);//pDC->SetMapMode(MM_TEXT);//MM_LOENGLISH
	pDc->SetWindowExt(1, 1);
	pDc->SetViewportExt(1, -1);
	pDc->SetBkMode(TRANSPARENT);

	// Align mark 그리기 //////////////////////////////////////////////////////////////////////////
	pDc->SelectObject(Pen_glay);
	rect.left = rect.right = (long)(-1.0 *WIDTH_RATIO);
	rect.top = rect.bottom = (long)(-1.0 *HEIGHT_RATIO);
	//rect.left -= 4;	rect.top -= 4;	rect.right += 4;	rect.bottom += 4;
	//pDC->Ellipse(rect);
	pDc->MoveTo(rect.left-4, rect.top);	pDc->LineTo(rect.left+4, rect.top);	
	pDc->MoveTo(rect.left, rect.top-4);	pDc->LineTo(rect.left, rect.top+4);	

	rect.left = rect.right = (long)(1.0 *WIDTH_RATIO);
	rect.top = rect.bottom = (long)(1.0 *HEIGHT_RATIO);
	//rect.left -= 4;	rect.top -= 4;	rect.right += 4;	rect.bottom += 4;
	//pDC->Ellipse(rect);
	pDc->MoveTo(rect.left-4, rect.top);	pDc->LineTo(rect.left+4, rect.top);	
	pDc->MoveTo(rect.left, rect.top-4);	pDc->LineTo(rect.left, rect.top+4);	
	////////////////////////////////////////////////////////////////////////////////////////////////

	SetTextColor(pDc->m_hDC, BLACK);

	pDc->RestoreDC(nDcNo);

	return;
}

void CGraphic_Cam_Overlay::DrawDispLine(CDC *pDC)
{
	return;
}




void CGraphic_Cam_Overlay::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	if(m_bNowPainting == TRUE)
		return;
	else
		m_bNowPainting = TRUE;

	if(FALSE)
	{
		EnterCriticalSection(critical_Updating);
		if (memDC_Buffer.m_hDC == NULL) 
		{	InitPreview();	}

		try
		{
				//dc.BitBlt( 0, 0, CurrRect1.Width(), CurrRect1.Height(), &memDC, -(int)((CurrRect1.Width())/2), -(int)((CurrRect1.Height()/2)), SRCCOPY ); // 화면에 그린다.
				//dc.StretchBlt(0, 0, CurrRect1.Width(), CurrRect1.Height(), &memDC,  -(int)((CurrRect1.Width())/2), (int)((CurrRect1.Height()/2)), CurrRect1.Width(), -CurrRect1.Height(), SRCCOPY);
				dc.StretchBlt(0, 0, CurrRect1.Width(), CurrRect1.Height(), &memDC_Buffer,  0, 0, CurrRect1.Width(), CurrRect1.Height(), SRCCOPY);
		}
		catch (...)
		{
			m_bNowPainting = FALSE;
		}
		LeaveCriticalSection(critical_Updating);
	}
	else
	{
		CRect CurrRect1;

		try
		{
			if(m_InputData.m_iDrawMode == DRAW_MODE_LASER)
			{
				CDC      memDC;
				CBitmap  Bitmap;

				GetClientRect(CurrRect1);
				CClientDC ScreenDC(this);//전체 스크린 DC를 얻는다.

				memDC.CreateCompatibleDC(&ScreenDC);// ScreenDC); //전체 스크린 DC와 호환되는 DC 를 만든다   
				Bitmap.CreateCompatibleBitmap(&ScreenDC, CurrRect1.Width(), CurrRect1.Height());   //스크린 DC와 호환되는 비트맵을 만든다.

				CBitmap* pOldBitmap = memDC.SelectObject(&Bitmap); // 비트맵 DC를 선택한다.

				DrawLaserPoint(&memDC);

				//	dc.BitBlt( 0, 0, CurrRect1.Width(), CurrRect1.Height(), &memDC, -(int)((CurrRect1.Width())/2), -(int)((CurrRect1.Height()/2)), SRCCOPY ); // 화면에 그린다.
				//	dc.StretchBlt(0, 0, CurrRect1.Width(), CurrRect1.Height(), &memDC,  -(int)((CurrRect1.Width())/2), (int)((CurrRect1.Height()/2)), CurrRect1.Width(), -CurrRect1.Height(), SRCCOPY);
				dc.StretchBlt(0, 0, CurrRect1.Width(), CurrRect1.Height(), &memDC,  0, 0, CurrRect1.Width(), CurrRect1.Height(), SRCCOPY);

				memDC.SelectObject(pOldBitmap);
			}
			else
			{
				
			}	
		}
		catch (...)
		{
			m_bNowPainting = FALSE;
		}
	}

	// 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
}
