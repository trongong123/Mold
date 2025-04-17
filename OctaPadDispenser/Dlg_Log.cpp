// Dlg_Log.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "OctaPadDispenser.h"
#include "Dlg_Log.h"

#include "MainFrm.h"
#include "OctaPadDispenserDoc.h"
#include "OctaPadDispenserView.h"


// CDlg_Log 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDlg_Log, CDialog)

CDlg_Log::CDlg_Log(CWnd* pParent /*=NULL*/)
: CDialog(CDlg_Log::IDD, pParent)
{

}

CDlg_Log::~CDlg_Log()
{
}

void CDlg_Log::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_COMBO_LOG_YEAR, m_comboLog_Year);
	DDX_Control(pDX, IDC_COMBO_LOG_MONTH, m_comboLog_Month);
	DDX_Control(pDX, IDC_COMBO_LOG_DAY, m_comboLog_Day);

	DDX_Control(pDX, IDC_LIST_ERROR_LOG, m_List_Log_Error);
	DDX_Control(pDX, IDC_LIST_ERROR_LOG_COUNT, m_List_Log_Count);
}


BEGIN_MESSAGE_MAP(CDlg_Log, CDialog)
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlg_Log, CDialog)
	ON_EVENT(CDlg_Log, IDC_EBTN_LOG_CLOSE, DISPID_CLICK, CDlg_Log::ClickEbtnLogClose, VTS_NONE)
	ON_EVENT(CDlg_Log, IDC_EBTN_LOG_SELECT_ERROR, DISPID_CLICK, CDlg_Log::ClickEbtnLogSelectError, VTS_NONE)
	ON_EVENT(CDlg_Log, IDC_EBTN_LOG_SELECT_LASER, DISPID_CLICK, CDlg_Log::ClickEbtnLogSelectLaser, VTS_NONE)
	ON_EVENT(CDlg_Log, IDC_EBTN_LOG_DAY_UP, DISPID_CLICK, CDlg_Log::ClickEbtnLogDayUp, VTS_NONE)
	ON_EVENT(CDlg_Log, IDC_EBTN_LOG_DAY_DOWN, DISPID_CLICK, CDlg_Log::ClickEbtnLogDayDown, VTS_NONE)
	ON_EVENT(CDlg_Log, IDC_EBTN_LOG_SELECT_ERROR_COUNT, DISPID_CLICK, CDlg_Log::ClickEbtnLogSelectErrorCount, VTS_NONE)
END_EVENTSINK_MAP()

// CDlg_Log 메시지 처리기입니다.


BOOL CDlg_Log::OnInitDialog()
{
	CDialog::OnInitDialog();

	CRect rectClient;

	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	COctaPadDispenserView *pView = (COctaPadDispenserView*)(pFrame->GetActiveView());
	if (pView != NULL)
	{	
		((COctaPadDispenserView*)pView)->GetWindowRect(&rectClient);
		SetWindowPos(NULL, rectClient.left+3, rectClient.top+50, 1018, 718, NULL);
	}

	m_cFontStyle.CreateFont(28,0,0,0, FW_BOLD, FALSE, FALSE, 0,0,0,0,0,0, _T("Cambria"));

	m_comboLog_Year.SetFont(&m_cFontStyle);
	m_comboLog_Month.SetFont(&m_cFontStyle);
	m_comboLog_Day.SetFont(&m_cFontStyle);

	CString str;
	m_CurrentTime = CTime::GetCurrentTime();

	int nYear = m_CurrentTime.GetYear();
	int nMonth = m_CurrentTime.GetMonth();
	int nDay = m_CurrentTime.GetDay();

	for(int i = 0; i < 20; i++)
	{
		str.Format("%d", i+2020);
		m_comboLog_Year.AddString((LPCTSTR)(str));

		if(nYear == i+2020)
		{
			m_comboLog_Year.SetCurSel(i);
		}
	}

	for(int i = 0; i < 12; i++)
	{
		str.Format("%d", i+1);
		m_comboLog_Month.AddString((LPCTSTR)(str));

		if(nMonth == i+1)
		{
			m_comboLog_Month.SetCurSel(i);
		}
	}

	for(int i = 0; i < 31; i++)
	{
		str.Format("%d", i+1);
		m_comboLog_Day.AddString((LPCTSTR)(str));

		if(nDay == i+1)
		{
			m_comboLog_Day.SetCurSel(i);
		}
	}

	m_iLogDisplayType = LOG_DISPLAY_ERROR;
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR))->SetOffice2003ColorNorth(SKYBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR_COUNT))->SetOffice2003ColorNorth(WHITE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_LASER))->SetOffice2003ColorNorth(WHITE);
	DisplayLogFile_Error(nYear, nMonth, nDay);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

BOOL CDlg_Log::PreTranslateMessage(MSG* pMsg)
{
	// It protects to finish program when ESC, ENTER Key is pressed.
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE)
		{
			pMsg->wParam = NULL;
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CDlg_Log::ClickEbtnLogClose()
{
	OnOK();
}

//void CDlg_Log::ClickEbtnLogTest()
//{
//	CString strTemp;
//	strTemp.Format("Laser Min/Max Over ( %.3f )", 0.006);
//	g_pDevice_LogCtrl->SaveLog(LOG_ERROR, 2515, strTemp);
//
//	//g_pDevice_LogCtrl->SaveLog(LOG_ERROR, STEP_TEMP, _T("aa"));
//}

void CDlg_Log::ClickEbtnLogDayUp()
{
	int nYear = m_comboLog_Year.GetCurSel() + 2020;
	int nMonth = m_comboLog_Month.GetCurSel() + 1;
	int nDay = m_comboLog_Day.GetCurSel() + 1;

	if(nDay == 1)
	{
		nDay = 31;
		if(nMonth == 1)
		{	nMonth = 12;	nYear--;	}
		else
		{	nMonth--;	}
	}
	else
	{	nDay--;	}

	m_comboLog_Year.SetCurSel(nYear-2020);
	m_comboLog_Month.SetCurSel(nMonth-1);
	m_comboLog_Day.SetCurSel(nDay-1);

	if(m_iLogDisplayType == LOG_DISPLAY_ERROR)
	{
		DisplayLogFile_Error(nYear, nMonth, nDay);
	}
	else if(m_iLogDisplayType == LOG_DISPLAY_ERROR_COUNT)
	{
		DisplayLogFile_Error_Count(nYear, nMonth, nDay);
	}
	else if(m_iLogDisplayType == LOG_DISPLAY_LASER)
	{
		DisplayLogFile_Laser(nYear, nMonth, nDay);
	}

	UpdateData(FALSE);
}

void CDlg_Log::ClickEbtnLogDayDown()
{
	int nYear = m_comboLog_Year.GetCurSel() + 2020;
	int nMonth = m_comboLog_Month.GetCurSel() + 1;
	int nDay = m_comboLog_Day.GetCurSel() + 1;

	if(nDay == 31)
	{
		nDay = 1;
		if(nMonth == 12)
		{	nMonth = 1;	nYear++;	}
		else
		{	nMonth++;	}
	}
	else
	{	nDay++;	}

	m_comboLog_Year.SetCurSel(nYear-2020);
	m_comboLog_Month.SetCurSel(nMonth-1);
	m_comboLog_Day.SetCurSel(nDay-1);

	if(m_iLogDisplayType == LOG_DISPLAY_ERROR)
	{
		DisplayLogFile_Error(nYear, nMonth, nDay);
	}
	else if(m_iLogDisplayType == LOG_DISPLAY_ERROR_COUNT)
	{
		DisplayLogFile_Error_Count(nYear, nMonth, nDay);
	}
	else if(m_iLogDisplayType == LOG_DISPLAY_LASER)
	{
		DisplayLogFile_Laser(nYear, nMonth, nDay);
	}

	UpdateData(FALSE);
}

void CDlg_Log::ClickEbtnLogSelectError()
{
	int nYear = m_comboLog_Year.GetCurSel() + 2020;
	int nMonth = m_comboLog_Month.GetCurSel() + 1;
	int nDay = m_comboLog_Day.GetCurSel() + 1;

	m_iLogDisplayType = LOG_DISPLAY_ERROR;
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR))->SetOffice2003ColorNorth(SKYBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR_COUNT))->SetOffice2003ColorNorth(WHITE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_LASER))->SetOffice2003ColorNorth(WHITE);
	DisplayLogFile_Error(nYear, nMonth, nDay);
}

BOOL CDlg_Log::DisplayLogFile_Error(int nYear, int nMonth, int nDay)
{
	m_List_Log_Error.ResetContent();
	m_List_Log_Count.ResetContent();

	int nMsgNo = 0;
	//CTime t = CTime::GetCurrentTime();
	CString strFolderTmp = _T("");
	CString strFileTmp = _T("");

	CString strRootFolderName = _T("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_EVENT");

	//strFolderTmp.Format(_T("%s\\%04d_%02d_%02d"), m_strRootFolderName, t.GetYear(), t.GetMonth(), t.GetDay());
	strFolderTmp.Format(_T("%s\\%04d_%02d_%02d"), strRootFolderName, nYear, nMonth, nDay);

	if (g_pDevice_LogCtrl->IsExistFolder(strFolderTmp) == FALSE)
	{
		return FALSE;
	}

	int i = 0; CString* strLogTmp = NULL; POSITION pstTmp = NULL; POSITION pstOldTmp = NULL;
	strLogTmp = new CString[1000];
	int nLogCount = 0;

	for(int nHour=0; nHour<24; nHour++)
	{
		strFileTmp.Format(_T("%04d_%02d_%02d_%02dh.log"), nYear, nMonth, nDay, nHour);
		CString strPath = _T("");
		strPath.Format(_T("%s\\%s"), strFolderTmp, strFileTmp);

		FILE	*hFP = NULL;

		if (g_pDevice_LogCtrl->IsExistFile(strPath)==FALSE)
		{
			//delete[] strLogTmp; strLogTmp = NULL;
			//return FALSE;
			continue;
		}
		else
		{
			CFile file;
			if(!file.Open(strPath,CFile::modeRead)) // CFile::modeCreate | CFile::modeWrite))
			{
				// delete[] strLogTmp; strLogTmp = NULL;
				// AfxMessageBox( "The file 'Log' was not opened\n" );
				// return FALSE;
				continue;
			}
			CArchive ar(&file, CArchive::load); // ::store);

			CString strReadTemp = _T("");

			while(TRUE)
			{
				if( ar.ReadString(strReadTemp) != FALSE )	// 파일에서 한줄씩 읽어서  strReadTemp에 저장
				{
					if(strReadTemp.Mid(15,5) == _T("[ERR]"))
					{
						m_List_Log_Error.InsertString(nLogCount, strReadTemp);
						nLogCount++;
					}
				}
				else
				{	
					break;
				}
			}
		}
	}

	CString strTemp = _T("");
	strTemp.Format("%d", nLogCount);
	m_List_Log_Count.InsertString(0, strTemp);
	UpdateData(FALSE);

	nMsgNo = m_List_Log_Error.GetCount();
	m_List_Log_Error.SetCurSel(nMsgNo);

	delete[] strLogTmp; strLogTmp = NULL;

	return TRUE;
}

void CDlg_Log::ClickEbtnLogSelectLaser()
{
	int nYear = m_comboLog_Year.GetCurSel() + 2020;
	int nMonth = m_comboLog_Month.GetCurSel() + 1;
	int nDay = m_comboLog_Day.GetCurSel() + 1;

	m_iLogDisplayType = LOG_DISPLAY_LASER;
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR))->SetOffice2003ColorNorth(WHITE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR_COUNT))->SetOffice2003ColorNorth(WHITE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_LASER))->SetOffice2003ColorNorth(SKYBLUE);
	DisplayLogFile_Laser(nYear, nMonth, nDay);
}

BOOL CDlg_Log::DisplayLogFile_Laser(int nYear, int nMonth, int nDay)
{
	m_List_Log_Error.ResetContent();
	m_List_Log_Count.ResetContent();

	int nMsgNo = 0;
	//CTime t = CTime::GetCurrentTime();
	CString strFolderTmp = _T("");
	CString strFileTmp = _T("");

	CString strRootFolderName = _T("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_EVENT");

	strFolderTmp.Format(_T("%s\\%04d_%02d_%02d"), strRootFolderName, nYear, nMonth, nDay);

	if (g_pDevice_LogCtrl->IsExistFolder(strFolderTmp) == FALSE)
	{
		return FALSE;
	}

	int i = 0; CString* strLogTmp = NULL; POSITION pstTmp = NULL; POSITION pstOldTmp = NULL;
	strLogTmp = new CString[1000];
	int nLogCount = 0;

	for(int nHour=0; nHour<24; nHour++)
	{
		strFileTmp.Format(_T("%04d_%02d_%02d_%02dh.log"), nYear, nMonth, nDay, nHour);
		CString strPath = _T("");
		strPath.Format(_T("%s\\%s"), strFolderTmp, strFileTmp);

		FILE	*hFP = NULL;

		if (g_pDevice_LogCtrl->IsExistFile(strPath)==FALSE)
		{
			//delete[] strLogTmp; strLogTmp = NULL;
			//return FALSE;
			continue;
		}
		else
		{
			CFile file;
			if(!file.Open(strPath,CFile::modeRead)) // CFile::modeCreate | CFile::modeWrite))
			{
				// delete[] strLogTmp; strLogTmp = NULL;
				// AfxMessageBox( "The file 'Log' was not opened\n" );
				// return FALSE;
				continue;
			}
			CArchive ar(&file, CArchive::load); // ::store);

			CString strReadTemp = _T("");

			while(TRUE)
			{
				if( ar.ReadString(strReadTemp) != FALSE )	// 파일에서 한줄씩 읽어서  strReadTemp에 저장
				{
					if(strReadTemp.Mid(15,5) == _T("[ERR]"))
					{
						// Laser 에러 관련 단어가 있으면 추가
						if(strReadTemp.Find(_T("Laser Data Error")) > -1)	
						{
							m_List_Log_Error.InsertString(nLogCount, strReadTemp);
							nLogCount++;
						}
						else if(strReadTemp.Find(_T("Laser Min/Max Over")) > -1)	
						{
							m_List_Log_Error.InsertString(nLogCount, strReadTemp);
							nLogCount++;
						}
						else if(strReadTemp.Find(_T("Laser Previous Value Min/Max Over")) > -1)	
						{
							m_List_Log_Error.InsertString(nLogCount, strReadTemp);
							nLogCount++;
						}
						else if(strReadTemp.Find(_T("Laser result is over")) > -1)	
						{
							m_List_Log_Error.InsertString(nLogCount, strReadTemp);
							nLogCount++;
						}
					}
				}
				else
				{	
					break;
				}
			}
		}
	}

	CString strTemp = _T("");
	strTemp.Format("%d", nLogCount);
	m_List_Log_Count.InsertString(0, strTemp);
	UpdateData(FALSE);

/*	CString strRootFolderName = _T("D:\\TOP\\CIPG_BONDING_LOG\\LOG_LASER_RESULT");

	strFolderTmp = strRootFolderName;

	if (g_pDevice_LogCtrl->IsExistFolder(strFolderTmp) == FALSE)
	{
		return FALSE;
	}

	int i = 0; CString* strLogTmp = NULL; POSITION pstTmp = NULL; POSITION pstOldTmp = NULL;
	strLogTmp = new CString[1000];

	strFileTmp.Format(_T("%04d-%02d-%02d.log"), nYear, nMonth, nDay);
	CString strPath = _T("");
	strPath.Format(_T("%s\\%s"), strFolderTmp, strFileTmp);

	FILE	*hFP = NULL;

	if (g_pDevice_LogCtrl->IsExistFile(strPath)==FALSE)
	{
		delete[] strLogTmp; strLogTmp = NULL;
		return FALSE;
	}
	else
	{
		CFile file;
		if(!file.Open(strPath,CFile::modeRead)) // CFile::modeCreate | CFile::modeWrite))
		{
			 delete[] strLogTmp; strLogTmp = NULL;
			// AfxMessageBox( "The file 'Log' was not opened\n" );
			 return FALSE;
		}
		CArchive ar(&file, CArchive::load); // ::store);

		CString strReadTemp = _T("");
		for(int i=0; i<1000; i++)		
		{
			if( ar.ReadString(strReadTemp) != FALSE )	// 파일에서 한줄씩 읽어서  strReadTemp에 저장
			{
				m_List_Log_Error.InsertString(i, strReadTemp);
			}
			else
			{	
				break;
			}
		}
	}
*/
	UpdateData(FALSE);

	nMsgNo = m_List_Log_Error.GetCount();
	m_List_Log_Error.SetCurSel(nMsgNo);

	delete[] strLogTmp; strLogTmp = NULL;

	return TRUE;
}

void CDlg_Log::ClickEbtnLogSelectErrorCount()
{
	int nYear = m_comboLog_Year.GetCurSel() + 2020;
	int nMonth = m_comboLog_Month.GetCurSel() + 1;
	int nDay = m_comboLog_Day.GetCurSel() + 1;

	m_iLogDisplayType = LOG_DISPLAY_ERROR_COUNT;
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR))->SetOffice2003ColorNorth(WHITE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_ERROR_COUNT))->SetOffice2003ColorNorth(SKYBLUE);
	((CBtnEnh*)GetDlgItem(IDC_EBTN_LOG_SELECT_LASER))->SetOffice2003ColorNorth(WHITE);
	DisplayLogFile_Error_Count(nYear, nMonth, nDay);
}

BOOL CDlg_Log::DisplayLogFile_Error_Count(int nYear, int nMonth, int nDay)
{
	m_List_Log_Error.ResetContent();
	m_List_Log_Count.ResetContent();

	int nMsgNo = 0;
	CString strFolderTmp = _T("");
	CString strFileTmp = _T("");

	CString strRootFolderName = _T("D:\\TOP\\WATCH_MOLDING_LOG\\LOG_EVENT");

	strFolderTmp.Format(_T("%s\\%04d_%02d_%02d"), strRootFolderName, nYear, nMonth, nDay);

	if (g_pDevice_LogCtrl->IsExistFolder(strFolderTmp) == FALSE)
	{
		return FALSE;
	}

	int i = 0; CString* strLogTmp = NULL; POSITION pstTmp = NULL; POSITION pstOldTmp = NULL;
	strLogTmp = new CString[1000];
	//int nLogCount = 0;

	m_ErrorCountList.iLineCount = 0;

	for(int nHour=0; nHour<24; nHour++)
	{
		strFileTmp.Format(_T("%04d_%02d_%02d_%02dh.log"), nYear, nMonth, nDay, nHour);
		CString strPath = _T("");
		strPath.Format(_T("%s\\%s"), strFolderTmp, strFileTmp);

		FILE	*hFP = NULL;

		if (g_pDevice_LogCtrl->IsExistFile(strPath)==FALSE)
		{
			//delete[] strLogTmp; strLogTmp = NULL;
			//return FALSE;
			continue;
		}
		else
		{
			CFile file;
			if(!file.Open(strPath,CFile::modeRead)) // CFile::modeCreate | CFile::modeWrite))
			{
				// delete[] strLogTmp; strLogTmp = NULL;
				// AfxMessageBox( "The file 'Log' was not opened\n" );
				// return FALSE;
				continue;
			}
			CArchive ar(&file, CArchive::load); // ::store);

			CString		strReadTemp = _T("");
			BOOL		bRepeat = FALSE;

			while(TRUE)
			{
				if( ar.ReadString(strReadTemp) != FALSE )	// 파일에서 한줄씩 읽어서  strReadTemp에 저장
				{
					if(strReadTemp.Mid(15,5) == _T("[ERR]"))
					{
						bRepeat = FALSE;

						// 반복된 에러 일때
						for(int k=0; k<m_ErrorCountList.iLineCount; k++)
						{
							// 변수가 들어가지 않을, 적당한 구간의 문자열을 비교
							if(strReadTemp.Mid(21,45) == m_ErrorCountList.strLog[k].Mid(21,45))
							{
								m_ErrorCountList.iCount[k]++;
								bRepeat = TRUE;
								break;
							}
						}
						// 처음 발생한 에러 일때 // 라인 추가
						if(bRepeat == FALSE)
						{
							m_List_Log_Error.InsertString(m_ErrorCountList.iLineCount, strReadTemp);
							m_ErrorCountList.iCount[m_ErrorCountList.iLineCount] = 1;
							m_ErrorCountList.strLog[m_ErrorCountList.iLineCount] = strReadTemp;
							m_ErrorCountList.iLineCount++;
						}
					}
				}
				else
				{	
					break;
				}
			}
		}
	}

	CString strTemp = _T("");
	for(int lineCount=0; lineCount<m_ErrorCountList.iLineCount; lineCount++)
	{
		strTemp.Format("%d", m_ErrorCountList.iCount[lineCount]);
		m_List_Log_Count.InsertString(lineCount, strTemp);
	}
	UpdateData(FALSE);

	nMsgNo = m_List_Log_Error.GetCount();
	m_List_Log_Error.SetCurSel(nMsgNo);

	delete[] strLogTmp; strLogTmp = NULL;

	return TRUE;
}
