// Dlg_Screw_Graph_Display.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Screw_Graph_Display.h"
#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"


// CDlg_Screw_Graph_Display 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Screw_Graph_Display, CDialog)

CDlg_Screw_Graph_Display::CDlg_Screw_Graph_Display(CWnd* pParent /*=NULL*/)
	: CDialog(CDlg_Screw_Graph_Display::IDD, pParent)
{

}

CDlg_Screw_Graph_Display::~CDlg_Screw_Graph_Display()
{
}

void CDlg_Screw_Graph_Display::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlg_Screw_Graph_Display, CDialog)
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CDlg_Screw_Graph_Display 메시지 처리기입니다.

BOOL CDlg_Screw_Graph_Display::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	if(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN)
		return TRUE;

	return CDialog::PreTranslateMessage(pMsg);
}

BOOL CDlg_Screw_Graph_Display::OnInitDialog()
{
	CDialog::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_nZeroPos_X = 0;
	m_nZeroPos_Y = 0;
	m_nPitchPx_X = 0;
	m_nPitchPx_Y = 0;

	m_nCountData = 5; //20

	m_bAdjustGraph = true;
	m_bMeasureGraph = false;

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDlg_Screw_Graph_Display::OnPaint()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserDoc *pDoc = (COctaPadDispenserDoc *)pFrame->GetActiveDocument();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CDialog::OnPaint()을(를) 호출하지 마십시오.

	CPaintDC ScrewGraph(this); // device context for painting
	CPen pen_BackGround(PS_SOLID, 2, RGB(255,255,255));	//White
	CPen pen_Plot(PS_SOLID, 3, RGB(0,0,0));	//Black
	CPen pen_Plot2(PS_DOT, 1, RGB(50,50,50));	//Gray 점선
	CPen pen_ErrorRange(PS_SOLID, 2, RGB(237,24,64));	//TOP
	CPen pen_ErrorRate(PS_SOLID, 2, RGB(0,125,195));	//Blue

	CBrush brush_BackGround(RGB(255,255,255));
	CBrush brush_Plot(RGB(0,0,0));
	CBrush brush_ErrorRange(RGB(237,24,64));
	CBrush brush_ErrorRate(RGB(0,125,195));

	CFont font_Text;
//	font_Text.CreateFontA(15,8,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH,"Courier New");


	m_nZeroPos_X = 50;	//50~310
	m_nZeroPos_Y = 140;	//140  //30~190
	m_nPitchPx_X = 60;	//65   //35*4=140
	m_nPitchPx_Y = 30;	//40   //30*4=120

	//BackGround
	ScrewGraph.SelectObject(&pen_BackGround);
	ScrewGraph.SelectObject(&brush_BackGround);	
	ScrewGraph.Rectangle(0,0,200,170); //(0,0,350,250)

	//Plot
	ScrewGraph.SelectObject(&pen_Plot);
	ScrewGraph.SelectObject(&brush_Plot);
	ScrewGraph.MoveTo(m_nZeroPos_X ,m_nZeroPos_Y-(m_nPitchPx_Y*4)-10);
	ScrewGraph.LineTo(m_nZeroPos_X,m_nZeroPos_Y);
	ScrewGraph.LineTo(m_nZeroPos_X+(m_nPitchPx_X*2)+10,m_nZeroPos_Y);

	ScrewGraph.SelectObject(&pen_Plot2);
	for(int line = 1; line <= 4; line++)
	{
		//Hrz
		ScrewGraph.MoveTo(m_nZeroPos_X, m_nZeroPos_Y-(m_nPitchPx_Y*line));
		ScrewGraph.LineTo(m_nZeroPos_X+(m_nPitchPx_X*2), m_nZeroPos_Y-(m_nPitchPx_Y*line));

		////Vtc
		//ScrewGraph.SelectObject(&pen_Plot2);
		//ScrewGraph.MoveTo(m_nZeroPos_X+(m_nPitchPx_X*line), m_nZeroPos_Y);
		//ScrewGraph.LineTo(m_nZeroPos_X+(m_nPitchPx_X*line), m_nZeroPos_Y-(m_nPitchPx_Y*4));
	}

	for(int line = 1; line <= 2; line++)
	{
		//Vtc
		ScrewGraph.SelectObject(&pen_Plot2);
		ScrewGraph.MoveTo(m_nZeroPos_X+(m_nPitchPx_X*line), m_nZeroPos_Y);
		ScrewGraph.LineTo(m_nZeroPos_X+(m_nPitchPx_X*line), m_nZeroPos_Y-(m_nPitchPx_Y*4));
	}

	//Error Range
	ScrewGraph.SelectObject(&pen_ErrorRange);
	ScrewGraph.MoveTo(m_nZeroPos_X, m_nZeroPos_Y-(m_nPitchPx_Y*3));
	ScrewGraph.LineTo(m_nZeroPos_X+(m_nPitchPx_X*2), m_nZeroPos_Y-(m_nPitchPx_Y*3));	//상한
	ScrewGraph.MoveTo(m_nZeroPos_X, m_nZeroPos_Y-(m_nPitchPx_Y*1));
	ScrewGraph.LineTo(m_nZeroPos_X+(m_nPitchPx_X*2), m_nZeroPos_Y-(m_nPitchPx_Y*1));	//하한


	//Text
	CString dErrorRange;
	ScrewGraph.SelectObject(&font_Text);
//	ScrewGraph.SetBkColor(RGB(255,255,255));
	ScrewGraph.SetBkMode(TRANSPARENT);
	
	ScrewGraph.TextOutA(m_nZeroPos_X+(m_nPitchPx_X*0)-4,m_nZeroPos_Y+10, "0");
	ScrewGraph.TextOutA(m_nZeroPos_X+(m_nPitchPx_X*1)-4,m_nZeroPos_Y+10, "5");
	ScrewGraph.TextOutA(m_nZeroPos_X+(m_nPitchPx_X*2)-4,m_nZeroPos_Y+10, "10");
	//ScrewGraph.TextOutA(m_nZeroPos_X+(m_nPitchPx_X*3)-4,m_nZeroPos_Y+10, "15");
	//ScrewGraph.TextOutA(m_nZeroPos_X+(m_nPitchPx_X*4)-4,m_nZeroPos_Y+10, "20");

	m_nCountData = 10;//20

	if(m_bAdjustGraph == TRUE)
	{
//		m_dErrorVal = pDoc->m_TesterRecipe.Recipe_Information.dAdjustError;
		m_dErrorVal = 0.0;

		for(int i=0;i<10;i++) //20
		{
			if(fabs(m_dMeasureErrorRate[i]) <= 2*m_dErrorVal) 
			{
				m_dErrorRate[i] = m_dMeasureErrorRate[i];
			}
			else if(m_dMeasureErrorRate[i] > 2*m_dErrorVal)
			{
				m_dErrorRate[i] = 2*m_dErrorVal;
			}
			else if(m_dMeasureErrorRate[i] < (-2)*m_dErrorVal)
			{
				m_dErrorRate[i] = (-2)*m_dErrorVal;
			}
		}
	}
	else if(m_bMeasureGraph == TRUE)
	{
//		m_dErrorVal = pDoc->m_TesterRecipe.Recipe_Information.dMeasureError;
		m_dErrorVal = 0.0;

		for(int i=0;i<10;i++) //20
		{
			if(fabs(m_dMeasureErrorRate[i]) <= 2*m_dErrorVal) 
			{
				m_dErrorRate[i] = m_dMeasureErrorRate[i];
			}
			else if(m_dMeasureErrorRate[i] > 2*m_dErrorVal)
			{
				m_dErrorRate[i] = 2*m_dErrorVal;
			}
			else if(m_dMeasureErrorRate[i] < (-2)*m_dErrorVal)
			{
				m_dErrorRate[i] = (-2)*m_dErrorVal;
			}
		}

	}

	//Error Rate 표기
	dErrorRange.Format(_T("%.1f"),  (2)*m_dErrorVal);
	ScrewGraph.TextOutA(10,m_nZeroPos_Y-(m_nPitchPx_Y*4)-10, dErrorRange);
	dErrorRange.Format(_T("%.1f"),  m_dErrorVal);
	ScrewGraph.TextOutA(10,m_nZeroPos_Y-(m_nPitchPx_Y*3)-10, dErrorRange);
	ScrewGraph.TextOutA(10,m_nZeroPos_Y-(m_nPitchPx_Y*2)-10, "0%");
	dErrorRange.Format(_T("%.1f"),  (-1)*m_dErrorVal);
	ScrewGraph.TextOutA(10,m_nZeroPos_Y-(m_nPitchPx_Y*1)-10, dErrorRange);
	dErrorRange.Format(_T("%.1f"),  (-2)*m_dErrorVal);
	ScrewGraph.TextOutA(10,m_nZeroPos_Y-(m_nPitchPx_Y*0)-10, dErrorRange);
	
/*
	UP : 30
	ER : 70
	0% : 110
	-ER: 150
	DN : 190

cnt	0	1	2	3	4		5		10		15		20
pos	50	63	76	89	102		115		180		245		310

*/
	m_dERperPX = m_dErrorVal/m_nPitchPx_Y;	//0.025% if ER1%
	m_nPXperCNT = m_nPitchPx_X/5;
	m_dZeroPercent = m_nZeroPos_Y-(m_nPitchPx_Y*2);

	ScrewGraph.SelectObject(&pen_ErrorRate);
	ScrewGraph.SelectObject(&brush_ErrorRate);

	if(m_nCountData >= 1)
	{
		ScrewGraph.MoveTo(m_nZeroPos_X, m_dZeroPercent - m_dErrorRate[m_nCountData-1]/m_dERperPX);
//		ScrewGraph.LineTo(m_nZeroPos_X, m_dZeroPercent - m_dErrorRate[m_nCountData-1]/m_dERperPX);
		ScrewGraph.Ellipse(m_nZeroPos_X-3, (m_dZeroPercent - m_dErrorRate[m_nCountData-1]/m_dERperPX)-3,
							m_nZeroPos_X+3, (m_dZeroPercent - m_dErrorRate[m_nCountData-1]/m_dERperPX)+3);
	}
	if(m_nCountData > 1)
	{
		for(int cnt = 2; cnt <= m_nCountData; cnt++)
		{
			ScrewGraph.LineTo(m_nZeroPos_X + m_nPXperCNT*cnt, m_dZeroPercent - m_dErrorRate[m_nCountData-cnt]/m_dERperPX);
		}
	}


}
