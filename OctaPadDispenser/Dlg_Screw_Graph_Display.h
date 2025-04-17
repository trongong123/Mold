#pragma once


// CDlg_Screw_Graph_Display 대화 상자입니다.

class CDlg_Screw_Graph_Display : public CDialog
{
	DECLARE_DYNAMIC(CDlg_Screw_Graph_Display)

public:
	CDlg_Screw_Graph_Display(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDlg_Screw_Graph_Display();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_Screw_Graph_Display };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	double m_dErrorRate[20];
	double m_dAdjustErrorRate[20];
	double m_dMeasureErrorRate[20];
	int m_nCountData;
	BOOL m_bAdjustGraph;
	BOOL m_bMeasureGraph;
	afx_msg void OnPaint();

	int m_nZeroPos_X;
	int m_nZeroPos_Y;
	int m_nPitchPx_X;
	int m_nPitchPx_Y;

	double m_dErrorVal;
	double m_dERperPX;	//ErrorRate/px
	int m_nPXperCNT;	//px/cnt
	double m_dZeroPercent;
};
