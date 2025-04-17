#pragma once


#define BUFF_SIZE  8192
#define WM_COMM_READ  (WM_USER+1)  

#define ASCII_LF  0x0A
#define ASCII_CR  0x0D
#define ASCII_XON  0x11
#define ASCII_XOFF  0x13

class CQueue
{
public:
	CQueue(void);
	~CQueue(void);

	BYTE buff[BUFF_SIZE];
	int m_iHead, m_iTail;
	void Clear();
	int GetSize();
	BOOL PutByte(BYTE b);
	BOOL GetByte(BYTE *pb);
};
