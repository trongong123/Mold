// Buffer.cpp: implementation of the CBuffer class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Buffer.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CBuffer::CBuffer()
{
	InitializeCriticalSection(&m_Crit);
	ClearBuffer();
}

CBuffer::~CBuffer()
{
	DeleteCriticalSection(&m_Crit);
}

void CBuffer::ClearBuffer()
{
	EnterCriticalSection(&m_Crit);
	m_nIndex = 0;
	m_nBase = 0;
	LeaveCriticalSection(&m_Crit);
}

void CBuffer::PutByte(BYTE c)
{
	EnterCriticalSection(&m_Crit);

	if (m_nIndex < 256)
	{
		m_Buffer[m_nIndex] = c;
		m_nIndex++;
	}

	LeaveCriticalSection(&m_Crit);
}

BOOL CBuffer::GetByte(BYTE* pc)
{
	EnterCriticalSection(&m_Crit);

	if (m_nBase == m_nIndex)
	{
		*pc = 0;
		LeaveCriticalSection(&m_Crit);
		return FALSE;
	}

	*pc = m_Buffer[m_nBase];
	m_nBase++;

	LeaveCriticalSection(&m_Crit);

	return TRUE;
}

BYTE CBuffer::GetByte()
{
	BYTE c = 0;

	EnterCriticalSection(&m_Crit);

	if (m_nBase == m_nIndex)
	{
		c = 0;
		LeaveCriticalSection(&m_Crit);
		return FALSE;
	}

	c = m_Buffer[m_nBase];
	m_nBase++;

	LeaveCriticalSection(&m_Crit);

	return c;
}