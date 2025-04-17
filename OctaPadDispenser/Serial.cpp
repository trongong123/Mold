#include "stdafx.h"
#include "serial.h"

#define MAXLIN 20

void CSerial::PortInitialize( short port_num )
{
	CString	initStr;
	
	SetCommPort( port_num );

	initStr.Format("%d,%c,%d,%d",9600,'N',8,1);
//	initStr.Format("%d,%c,%d,%d",38400,'N',8,1);

	SetSettings( initStr );

	SetInputMode( 1 );	// comminputMode: Binary ; 0:TEXT 1:Binary
	SetRThreshold( 1 ); // every time event 
	SetInputLen(0);     // receive entry data
}

void CSerial::DoEvents()
{
	MSG	msg;

	while(	GetOutBufferCount() && 
			::PeekMessage( &msg,NULL,0,0,PM_NOREMOVE ) )
	{
		if( !AfxGetThread()->PumpMessage() )
			return;		
	}
}

void CSerial::SendStr(CString str)
{
	VARIANT	var;

	var.vt = VT_BSTR;
	var.bstrVal = str.AllocSysString();

	CMSComm::SetOutput( var );

	DoEvents();

	SysFreeString( var.bstrVal );
}

