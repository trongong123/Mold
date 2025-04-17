/* this file contains the actual definitions of */
/* the IIDs and CLSIDs */

/* link this file in with the server and any clients */


/* File created by MIDL compiler version 5.01.0164 */
/* at Wed Aug 26 11:53:17 2009
 */
/* Compiler settings for D:\BUSINESS\04_PROGRAM\FASTECH\DISP_COM Project ver2.2.0\COMDispenser\COMDispenser.idl:
    Oicf (OptLev=i2), W1, Zp8, env=Win32, ms_ext, c_ext
    error checks: allocation ref bounds_check enum stub_data 
*/
//@@MIDL_FILE_HEADING(  )
#ifdef __cplusplus
extern "C"{ 
#endif 


#ifndef __IID_DEFINED__
#define __IID_DEFINED__

typedef struct _IID
{
    unsigned long x;
    unsigned short s1;
    unsigned short s2;
    unsigned char  c[8];
} IID;

#endif // __IID_DEFINED__

#ifndef CLSID_DEFINED
#define CLSID_DEFINED
typedef IID CLSID;
#endif // CLSID_DEFINED

const IID IID_ITcpManager = {0xD080D456,0x49A4,0x4A0D,{0xA7,0x26,0x74,0x0F,0xAA,0x7D,0x74,0x3A}};


const IID LIBID_COMDISPENSERLib = {0xEBCA82AD,0x5046,0x4BEB,{0x9D,0x0C,0x05,0xAB,0x64,0xC2,0x45,0x27}};


const CLSID CLSID_TcpManager = {0x356622A7,0x9BAF,0x4548,{0xB3,0x27,0x48,0xA2,0x01,0xEA,0xDB,0x0B}};


#ifdef __cplusplus
}
#endif

