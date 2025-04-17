// Buffer.h: interface for the CBuffer class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BUFFER_H__4551B455_7E7B_4D58_876E_4ABE0B2A92A4__INCLUDED_)
#define AFX_BUFFER_H__4551B455_7E7B_4D58_876E_4ABE0B2A92A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

// #define MAX_BUFFER_SIZE		256

class CBuffer  
{
public:
	CBuffer();
	virtual ~CBuffer();

protected:
	BYTE	m_Buffer[256];

	BYTE	m_nIndex;
	BYTE	m_nBase;

	CRITICAL_SECTION	m_Crit;

public:
	void	ClearBuffer();
	BYTE	GetBufferSize()	{return (m_nIndex - m_nBase);}
	void	PutByte(BYTE c);
	BOOL	GetByte(BYTE* pc);
	BYTE	GetByte();
};

#endif // !defined(AFX_BUFFER_H__4551B455_7E7B_4D58_876E_4ABE0B2A92A4__INCLUDED_)
