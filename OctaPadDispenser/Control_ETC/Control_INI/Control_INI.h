#pragma once

//#include "resource.h"

class AFX_EXT_CLASS CControl_INI
{
public:
	CControl_INI(void);
	~CControl_INI(void);

private:
	CString	m_strINIFilePath;
	bool	m_bInit;
	BOOL Init();

//protected:
//	static CControl_INI* m_pInstance;

public:
	virtual BOOL InitInstance();
	static void Release();
	CString GetCurrentPath();
	BOOL SetINIPath(CString strPath);
	int		GetIntValue(CString strSection, CString strKey);
	double	GetDblValue(CString strSection, CString strKey);
	CString GetStrValue(CString strSection, CString strKey);
	void SetValue(CString strSection, CString strKey, int iValue);
	void SetValue(CString strSection, CString strKey, double dblValue, int iDecimalPoint = 3);	//iDecimalMax = 7
	void SetValue(CString strSection, CString strKey, CString strValue);
};

static CControl_INI* m_pInstance;

