#pragma once


// CGraphic_Cam_Overlay

#define DRAW_MODE_LASER		0
#define DRAW_MODE_LINE		1



typedef struct _INPUT_DATA {
	int  m_iDrawMode;	// 0: // 1:
	double FOV_WIDTH;
	double FOV_HEIGHT;
}INPUT_DATA;

class CGraphic_Cam_Overlay : public CWnd
{
	DECLARE_DYNAMIC(CGraphic_Cam_Overlay)

public:
	CGraphic_Cam_Overlay();
	virtual ~CGraphic_Cam_Overlay();


public:

	CPen *OldPen;
	CPen *Pen_black;
	CPen *Pen_white;
	CPen *Pen_glay;
	CPen *Pen_green;
	CPen *Pen_red1;
	CPen *Pen_red2;
	CPen *Pen_red3;
	CPen *Pen_blue1;
	CPen *Pen_blue2;
	CPen *Pen_blue3;

	CBrush *OldBrush;
	CBrush *Brush_Red;
	CBrush *Brush_Black;
	CBrush *Brush_LightRed;
	CBrush *Brush_LightBlue;
	CBrush *Brush_white;
	CBrush *Brush_lightgray;
	CBrush *Brush_whitegray;
	CBrush *Brush_Green;
	CBrush *Brush_LightGreen;


	CRect	CurrRect1;
	CDC     memDC_Buffer;
	CBitmap Bitmap_Buffer;

	double WIDTH_RATIO;
	double HEIGHT_RATIO;

	CCriticalSection  critical_Updating;

	INPUT_DATA	m_InputData;


public:
	void InitPreview();
	void UpdateBuffer();

	BOOL m_bNowPainting;

	void DrawLaserPoint(CDC *pDC);
	void DrawDispLine(CDC *pDC);

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
};


