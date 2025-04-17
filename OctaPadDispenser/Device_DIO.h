#pragma once

class CDevice_DIO
{
public:

	CDevice_DIO();
	virtual~CDevice_DIO();

	CString strLog;

	////////////////////////////////////////////////////////////////////////////////////
	//  Basic Functions
	////////////////////////////////////////////////////////////////////////////////////

	BOOL Dio_Board_Init(int iBdNo, BOOL bBdInit);
	BOOL Dio_Board_Close(int iBdNo);

	BOOL Dio_Library_Open_Reset();
	BOOL Dio_Library_Open_NoReset();
	BOOL Dio_Library_Close();

	BOOL Dio_Module_Check_Exist();

	//long Dio_Info_Get_Input_Count();
	//long Dio_Info_Get_Output_Count();
	//long Dio_Info_Get_Module(int iBdNo, long lAxisNo);

	BOOL Dio_Basic_Parameter(int iBdNo);

	BOOL Dio_OutBitWrite(unsigned short BitAddr, BOOL bOnOff);
	BOOL Dio_OutBitRead(unsigned short BitAddr);
	BOOL Dio_InBitRead(unsigned short BitAddr);

	long GetEtherCATAxisNo(unsigned short BitAddr);//YJCHO
	long GetEtherCATBitNo(long lAxisNo, unsigned short BitAddr);//YJCHO
	long GetEtherCATModuleNo(unsigned short BitAddr);//YJCHO
	long GetEtherCATBitOffset(long lModuleNo, unsigned short BitAddr);//YJCHO
	
	unsigned short Dio_OutWrite(unsigned short DeviceNumber, unsigned short Value);
	unsigned short Dio_OutRead(unsigned short DeviceNumber);
	unsigned short Dio_InRead(unsigned short DeviceNumber);	


};
