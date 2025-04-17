/* this ALWAYS GENERATED file contains the definitions for the interfaces */


/* File created by MIDL compiler version 5.01.0164 */
/* at Wed Aug 26 11:53:17 2009
 */
/* Compiler settings for D:\BUSINESS\04_PROGRAM\FASTECH\DISP_COM Project ver2.2.0\COMDispenser\COMDispenser.idl:
    Oicf (OptLev=i2), W1, Zp8, env=Win32, ms_ext, c_ext
    error checks: allocation ref bounds_check enum stub_data 
*/
//@@MIDL_FILE_HEADING(  )


/* verify that the <rpcndr.h> version is high enough to compile this file*/
#ifndef __REQUIRED_RPCNDR_H_VERSION__
#define __REQUIRED_RPCNDR_H_VERSION__ 440
#endif

#include "rpc.h"
#include "rpcndr.h"

#ifndef __RPCNDR_H_VERSION__
#error this stub requires an updated version of <rpcndr.h>
#endif // __RPCNDR_H_VERSION__

#ifndef COM_NO_WINDOWS_H
#include <winsock2.h>
#include "windows.h"
#include "ole2.h"
#endif /*COM_NO_WINDOWS_H*/

#ifndef __COMDispenser_h__
#define __COMDispenser_h__

#ifdef __cplusplus
extern "C"{
#endif 

/* Forward Declarations */ 

#ifndef __ITcpManager_FWD_DEFINED__
#define __ITcpManager_FWD_DEFINED__
typedef interface ITcpManager ITcpManager;
#endif 	/* __ITcpManager_FWD_DEFINED__ */


#ifndef __TcpManager_FWD_DEFINED__
#define __TcpManager_FWD_DEFINED__

#ifdef __cplusplus
typedef class TcpManager TcpManager;
#else
typedef struct TcpManager TcpManager;
#endif /* __cplusplus */

#endif 	/* __TcpManager_FWD_DEFINED__ */


/* header files for imported files */
#include "oaidl.h"
#include "ocidl.h"

void __RPC_FAR * __RPC_USER MIDL_user_allocate(size_t);
void __RPC_USER MIDL_user_free( void __RPC_FAR * ); 

#ifndef __ITcpManager_INTERFACE_DEFINED__
#define __ITcpManager_INTERFACE_DEFINED__

/* interface ITcpManager */
/* [unique][helpstring][dual][uuid][object] */ 


EXTERN_C const IID IID_ITcpManager;

#if defined(__cplusplus) && !defined(CINTERFACE)
    
    MIDL_INTERFACE("D080D456-49A4-4A0D-A726-740FAA7D743A")
    ITcpManager : public IDispatch
    {
    public:
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE Ping( 
            /* [in] */ BYTE sb1,
            /* [in] */ BYTE sb2,
            /* [in] */ BYTE sb3,
            /* [in] */ BYTE sb4,
            /* [retval][out] */ BOOL __RPC_FAR *bPing) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE MakeNewSocket( 
            /* [in] */ BYTE sb1,
            /* [in] */ BYTE sb2,
            /* [in] */ BYTE sb3,
            /* [in] */ BYTE sb4,
            /* [in] */ WORD wPort,
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE RemoveAllSocket( void) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE RemoveBrokenSocket( void) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetSocketCount( 
            /* [retval][out] */ int __RPC_FAR *nCount) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE IsSocketExist( 
            /* [in] */ BYTE sb1,
            /* [in] */ BYTE sb2,
            /* [in] */ BYTE sb3,
            /* [in] */ BYTE sb4,
            /* [retval][out] */ BOOL __RPC_FAR *bExist) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE IsBdIDExist( 
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ BOOL __RPC_FAR *bExist) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE Reconnect( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE Recommunicate( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetIPAddress( 
            /* [in] */ BYTE iBdID,
            /* [in] */ int index,
            /* [retval][out] */ BYTE __RPC_FAR *sb) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetSocketState( 
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ DWORD __RPC_FAR *dwState) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoGetSWInfo( 
            /* [in] */ BYTE iBdID,
            /* [in] */ DWORD dwBuffLen,
            /* [retval][out] */ VARIANT __RPC_FAR *pStrBuff) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoGetProgram( 
            /* [in] */ BYTE iBdID,
            /* [in] */ WORD wProgram,
            /* [retval][out] */ VARIANT __RPC_FAR *pProgram) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoSaveProgram( 
            /* [in] */ BYTE iBdID,
            /* [in] */ WORD wProgram,
            /* [in] */ VARIANT vProgram) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoGetParameter( 
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ VARIANT __RPC_FAR *pParam) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoSetParameter( 
            /* [in] */ BYTE iBdID,
            /* [in] */ VARIANT vParam) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoSetZeroPressure( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoStartSetVacuum( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoStopSetVacuum( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoSampling( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoStartDispensing( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoStopDispensing( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoResetDispenserCounter( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoTest( 
            /* [in] */ BYTE iBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoGetCurrentState( 
            /* [in] */ BYTE iBdID,
            /* [out] */ BYTE __RPC_FAR *pState,
            /* [out] */ BYTE __RPC_FAR *pError,
            /* [out] */ long __RPC_FAR *pPressure,
            /* [out] */ WORD __RPC_FAR *pFluidValue,
            /* [out] */ DWORD __RPC_FAR *pDispCount,
            /* [out] */ long __RPC_FAR *pRefPressure,
            /* [out] */ long __RPC_FAR *pVacRef,
			/* [out] */ WORD __RPC_FAR *pPressControlCount) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetCurrentState( 
            /* [in] */ BYTE iBdID,
            /* [out] */ BYTE __RPC_FAR *pState,
            /* [out] */ BYTE __RPC_FAR *pError,
            /* [out] */ long __RPC_FAR *pPressure,
            /* [out] */ WORD __RPC_FAR *pFluidValue,
            /* [out] */ DWORD __RPC_FAR *pDispCount) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoGetSysParameter( 
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ VARIANT __RPC_FAR *pData) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoSetSysParameter( 
            /* [in] */ BYTE iBdID,
            /* [in] */ VARIANT vData) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE DoResetError( 
            /* [in] */ BYTE iBdID,
            /* [in] */ WORD wErrorMask) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetFirstBdID( 
            /* [retval][out] */ BYTE __RPC_FAR *iFirstBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetLastBdID( 
            /* [retval][out] */ BYTE __RPC_FAR *iLastBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetPrevBdID( 
            /* [in] */ BYTE iBDID,
            /* [retval][out] */ BYTE __RPC_FAR *iPrevBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE GetNextBdID( 
            /* [in] */ BYTE iBDID,
            /* [retval][out] */ BYTE __RPC_FAR *iNextBdID) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE SetCornerControl( 
            /* [in] */ BYTE iBdID,
            /* [in] */ VARIANT vParam) = 0;
        
        virtual /* [helpstring][id] */ HRESULT STDMETHODCALLTYPE SetCornerProfile( 
            /* [in] */ BYTE iBdID,
            /* [in] */ BYTE iCornerNo,
            /* [in] */ VARIANT vData) = 0;
        
    };
    
#else 	/* C style interface */

    typedef struct ITcpManagerVtbl
    {
        BEGIN_INTERFACE
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *QueryInterface )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [iid_is][out] */ void __RPC_FAR *__RPC_FAR *ppvObject);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *AddRef )( 
            ITcpManager __RPC_FAR * This);
        
        ULONG ( STDMETHODCALLTYPE __RPC_FAR *Release )( 
            ITcpManager __RPC_FAR * This);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfoCount )( 
            ITcpManager __RPC_FAR * This,
            /* [out] */ UINT __RPC_FAR *pctinfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetTypeInfo )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ UINT iTInfo,
            /* [in] */ LCID lcid,
            /* [out] */ ITypeInfo __RPC_FAR *__RPC_FAR *ppTInfo);
        
        HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIDsOfNames )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ REFIID riid,
            /* [size_is][in] */ LPOLESTR __RPC_FAR *rgszNames,
            /* [in] */ UINT cNames,
            /* [in] */ LCID lcid,
            /* [size_is][out] */ DISPID __RPC_FAR *rgDispId);
        
        /* [local] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Invoke )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ DISPID dispIdMember,
            /* [in] */ REFIID riid,
            /* [in] */ LCID lcid,
            /* [in] */ WORD wFlags,
            /* [out][in] */ DISPPARAMS __RPC_FAR *pDispParams,
            /* [out] */ VARIANT __RPC_FAR *pVarResult,
            /* [out] */ EXCEPINFO __RPC_FAR *pExcepInfo,
            /* [out] */ UINT __RPC_FAR *puArgErr);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Ping )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE sb1,
            /* [in] */ BYTE sb2,
            /* [in] */ BYTE sb3,
            /* [in] */ BYTE sb4,
            /* [retval][out] */ BOOL __RPC_FAR *bPing);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *MakeNewSocket )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE sb1,
            /* [in] */ BYTE sb2,
            /* [in] */ BYTE sb3,
            /* [in] */ BYTE sb4,
            /* [in] */ WORD wPort,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *RemoveAllSocket )( 
            ITcpManager __RPC_FAR * This);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *RemoveBrokenSocket )( 
            ITcpManager __RPC_FAR * This);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetSocketCount )( 
            ITcpManager __RPC_FAR * This,
            /* [retval][out] */ int __RPC_FAR *nCount);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *IsSocketExist )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE sb1,
            /* [in] */ BYTE sb2,
            /* [in] */ BYTE sb3,
            /* [in] */ BYTE sb4,
            /* [retval][out] */ BOOL __RPC_FAR *bExist);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *IsBdIDExist )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ BOOL __RPC_FAR *bExist);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Reconnect )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *Recommunicate )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetIPAddress )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ int index,
            /* [retval][out] */ BYTE __RPC_FAR *sb);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetSocketState )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ DWORD __RPC_FAR *dwState);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoGetSWInfo )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ DWORD dwBuffLen,
            /* [retval][out] */ VARIANT __RPC_FAR *pStrBuff);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoGetProgram )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ WORD wProgram,
            /* [retval][out] */ VARIANT __RPC_FAR *pProgram);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoSaveProgram )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ WORD wProgram,
            /* [in] */ VARIANT vProgram);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoGetParameter )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ VARIANT __RPC_FAR *pParam);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoSetParameter )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ VARIANT vParam);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoSetZeroPressure )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoStartSetVacuum )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoStopSetVacuum )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoSampling )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoStartDispensing )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoStopDispensing )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoResetDispenserCounter )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoTest )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoGetCurrentState )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [out] */ BYTE __RPC_FAR *pState,
            /* [out] */ BYTE __RPC_FAR *pError,
            /* [out] */ long __RPC_FAR *pPressure,
            /* [out] */ WORD __RPC_FAR *pFluidValue,
            /* [out] */ DWORD __RPC_FAR *pDispCount,
            /* [out] */ long __RPC_FAR *pRefPressure,
            /* [out] */ long __RPC_FAR *pVacRef,
			/* [out] */ WORD __RPC_FAR *pPressControlCount);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetCurrentState )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [out] */ BYTE __RPC_FAR *pState,
            /* [out] */ BYTE __RPC_FAR *pError,
            /* [out] */ long __RPC_FAR *pPressure,
            /* [out] */ WORD __RPC_FAR *pFluidValue,
            /* [out] */ DWORD __RPC_FAR *pDispCount);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoGetSysParameter )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [retval][out] */ VARIANT __RPC_FAR *pData);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoSetSysParameter )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ VARIANT vData);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *DoResetError )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ WORD wErrorMask);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetFirstBdID )( 
            ITcpManager __RPC_FAR * This,
            /* [retval][out] */ BYTE __RPC_FAR *iFirstBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetLastBdID )( 
            ITcpManager __RPC_FAR * This,
            /* [retval][out] */ BYTE __RPC_FAR *iLastBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetPrevBdID )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBDID,
            /* [retval][out] */ BYTE __RPC_FAR *iPrevBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *GetNextBdID )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBDID,
            /* [retval][out] */ BYTE __RPC_FAR *iNextBdID);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *SetCornerControl )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ VARIANT vParam);
        
        /* [helpstring][id] */ HRESULT ( STDMETHODCALLTYPE __RPC_FAR *SetCornerProfile )( 
            ITcpManager __RPC_FAR * This,
            /* [in] */ BYTE iBdID,
            /* [in] */ BYTE iCornerNo,
            /* [in] */ VARIANT vData);
        
        END_INTERFACE
    } ITcpManagerVtbl;

    interface ITcpManager
    {
        CONST_VTBL struct ITcpManagerVtbl __RPC_FAR *lpVtbl;
    };

    

#ifdef COBJMACROS


#define ITcpManager_QueryInterface(This,riid,ppvObject)	\
    (This)->lpVtbl -> QueryInterface(This,riid,ppvObject)

#define ITcpManager_AddRef(This)	\
    (This)->lpVtbl -> AddRef(This)

#define ITcpManager_Release(This)	\
    (This)->lpVtbl -> Release(This)


#define ITcpManager_GetTypeInfoCount(This,pctinfo)	\
    (This)->lpVtbl -> GetTypeInfoCount(This,pctinfo)

#define ITcpManager_GetTypeInfo(This,iTInfo,lcid,ppTInfo)	\
    (This)->lpVtbl -> GetTypeInfo(This,iTInfo,lcid,ppTInfo)

#define ITcpManager_GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)	\
    (This)->lpVtbl -> GetIDsOfNames(This,riid,rgszNames,cNames,lcid,rgDispId)

#define ITcpManager_Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)	\
    (This)->lpVtbl -> Invoke(This,dispIdMember,riid,lcid,wFlags,pDispParams,pVarResult,pExcepInfo,puArgErr)


#define ITcpManager_Ping(This,sb1,sb2,sb3,sb4,bPing)	\
    (This)->lpVtbl -> Ping(This,sb1,sb2,sb3,sb4,bPing)

#define ITcpManager_MakeNewSocket(This,sb1,sb2,sb3,sb4,wPort,iBdID)	\
    (This)->lpVtbl -> MakeNewSocket(This,sb1,sb2,sb3,sb4,wPort,iBdID)

#define ITcpManager_RemoveAllSocket(This)	\
    (This)->lpVtbl -> RemoveAllSocket(This)

#define ITcpManager_RemoveBrokenSocket(This)	\
    (This)->lpVtbl -> RemoveBrokenSocket(This)

#define ITcpManager_GetSocketCount(This,nCount)	\
    (This)->lpVtbl -> GetSocketCount(This,nCount)

#define ITcpManager_IsSocketExist(This,sb1,sb2,sb3,sb4,bExist)	\
    (This)->lpVtbl -> IsSocketExist(This,sb1,sb2,sb3,sb4,bExist)

#define ITcpManager_IsBdIDExist(This,iBdID,bExist)	\
    (This)->lpVtbl -> IsBdIDExist(This,iBdID,bExist)

#define ITcpManager_Reconnect(This,iBdID)	\
    (This)->lpVtbl -> Reconnect(This,iBdID)

#define ITcpManager_Recommunicate(This,iBdID)	\
    (This)->lpVtbl -> Recommunicate(This,iBdID)

#define ITcpManager_GetIPAddress(This,iBdID,index,sb)	\
    (This)->lpVtbl -> GetIPAddress(This,iBdID,index,sb)

#define ITcpManager_GetSocketState(This,iBdID,dwState)	\
    (This)->lpVtbl -> GetSocketState(This,iBdID,dwState)

#define ITcpManager_DoGetSWInfo(This,iBdID,dwBuffLen,pStrBuff)	\
    (This)->lpVtbl -> DoGetSWInfo(This,iBdID,dwBuffLen,pStrBuff)

#define ITcpManager_DoGetProgram(This,iBdID,wProgram,pProgram)	\
    (This)->lpVtbl -> DoGetProgram(This,iBdID,wProgram,pProgram)

#define ITcpManager_DoSaveProgram(This,iBdID,wProgram,vProgram)	\
    (This)->lpVtbl -> DoSaveProgram(This,iBdID,wProgram,vProgram)

#define ITcpManager_DoGetParameter(This,iBdID,pParam)	\
    (This)->lpVtbl -> DoGetParameter(This,iBdID,pParam)

#define ITcpManager_DoSetParameter(This,iBdID,vParam)	\
    (This)->lpVtbl -> DoSetParameter(This,iBdID,vParam)

#define ITcpManager_DoSetZeroPressure(This,iBdID)	\
    (This)->lpVtbl -> DoSetZeroPressure(This,iBdID)

#define ITcpManager_DoStartSetVacuum(This,iBdID)	\
    (This)->lpVtbl -> DoStartSetVacuum(This,iBdID)

#define ITcpManager_DoStopSetVacuum(This,iBdID)	\
    (This)->lpVtbl -> DoStopSetVacuum(This,iBdID)

#define ITcpManager_DoSampling(This,iBdID)	\
    (This)->lpVtbl -> DoSampling(This,iBdID)

#define ITcpManager_DoStartDispensing(This,iBdID)	\
    (This)->lpVtbl -> DoStartDispensing(This,iBdID)

#define ITcpManager_DoStopDispensing(This,iBdID)	\
    (This)->lpVtbl -> DoStopDispensing(This,iBdID)

#define ITcpManager_DoResetDispenserCounter(This,iBdID)	\
    (This)->lpVtbl -> DoResetDispenserCounter(This,iBdID)

#define ITcpManager_DoTest(This,iBdID)	\
    (This)->lpVtbl -> DoTest(This,iBdID)

#define ITcpManager_DoGetCurrentState(This,iBdID,pState,pError,pPressure,pFluidValue,pDispCount,pRefPressure,pVacRef,pPressControlCount)	\
    (This)->lpVtbl -> DoGetCurrentState(This,iBdID,pState,pError,pPressure,pFluidValue,pDispCount,pRefPressure,pVacRef,pPressControlCount)

#define ITcpManager_GetCurrentState(This,iBdID,pState,pError,pPressure,pFluidValue,pDispCount)	\
    (This)->lpVtbl -> GetCurrentState(This,iBdID,pState,pError,pPressure,pFluidValue,pDispCount)

#define ITcpManager_DoGetSysParameter(This,iBdID,pData)	\
    (This)->lpVtbl -> DoGetSysParameter(This,iBdID,pData)

#define ITcpManager_DoSetSysParameter(This,iBdID,vData)	\
    (This)->lpVtbl -> DoSetSysParameter(This,iBdID,vData)

#define ITcpManager_DoResetError(This,iBdID,wErrorMask)	\
    (This)->lpVtbl -> DoResetError(This,iBdID,wErrorMask)

#define ITcpManager_GetFirstBdID(This,iFirstBdID)	\
    (This)->lpVtbl -> GetFirstBdID(This,iFirstBdID)

#define ITcpManager_GetLastBdID(This,iLastBdID)	\
    (This)->lpVtbl -> GetLastBdID(This,iLastBdID)

#define ITcpManager_GetPrevBdID(This,iBDID,iPrevBdID)	\
    (This)->lpVtbl -> GetPrevBdID(This,iBDID,iPrevBdID)

#define ITcpManager_GetNextBdID(This,iBDID,iNextBdID)	\
    (This)->lpVtbl -> GetNextBdID(This,iBDID,iNextBdID)

#define ITcpManager_SetCornerControl(This,iBdID,vParam)	\
    (This)->lpVtbl -> SetCornerControl(This,iBdID,vParam)

#define ITcpManager_SetCornerProfile(This,iBdID,iCornerNo,vData)	\
    (This)->lpVtbl -> SetCornerProfile(This,iBdID,iCornerNo,vData)

#endif /* COBJMACROS */


#endif 	/* C style interface */



/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_Ping_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE sb1,
    /* [in] */ BYTE sb2,
    /* [in] */ BYTE sb3,
    /* [in] */ BYTE sb4,
    /* [retval][out] */ BOOL __RPC_FAR *bPing);


void __RPC_STUB ITcpManager_Ping_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_MakeNewSocket_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE sb1,
    /* [in] */ BYTE sb2,
    /* [in] */ BYTE sb3,
    /* [in] */ BYTE sb4,
    /* [in] */ WORD wPort,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_MakeNewSocket_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_RemoveAllSocket_Proxy( 
    ITcpManager __RPC_FAR * This);


void __RPC_STUB ITcpManager_RemoveAllSocket_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_RemoveBrokenSocket_Proxy( 
    ITcpManager __RPC_FAR * This);


void __RPC_STUB ITcpManager_RemoveBrokenSocket_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetSocketCount_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [retval][out] */ int __RPC_FAR *nCount);


void __RPC_STUB ITcpManager_GetSocketCount_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_IsSocketExist_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE sb1,
    /* [in] */ BYTE sb2,
    /* [in] */ BYTE sb3,
    /* [in] */ BYTE sb4,
    /* [retval][out] */ BOOL __RPC_FAR *bExist);


void __RPC_STUB ITcpManager_IsSocketExist_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_IsBdIDExist_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [retval][out] */ BOOL __RPC_FAR *bExist);


void __RPC_STUB ITcpManager_IsBdIDExist_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_Reconnect_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_Reconnect_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_Recommunicate_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_Recommunicate_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetIPAddress_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ int index,
    /* [retval][out] */ BYTE __RPC_FAR *sb);


void __RPC_STUB ITcpManager_GetIPAddress_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetSocketState_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [retval][out] */ DWORD __RPC_FAR *dwState);


void __RPC_STUB ITcpManager_GetSocketState_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoGetSWInfo_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ DWORD dwBuffLen,
    /* [retval][out] */ VARIANT __RPC_FAR *pStrBuff);


void __RPC_STUB ITcpManager_DoGetSWInfo_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoGetProgram_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ WORD wProgram,
    /* [retval][out] */ VARIANT __RPC_FAR *pProgram);


void __RPC_STUB ITcpManager_DoGetProgram_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoSaveProgram_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ WORD wProgram,
    /* [in] */ VARIANT vProgram);


void __RPC_STUB ITcpManager_DoSaveProgram_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoGetParameter_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [retval][out] */ VARIANT __RPC_FAR *pParam);


void __RPC_STUB ITcpManager_DoGetParameter_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoSetParameter_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ VARIANT vParam);


void __RPC_STUB ITcpManager_DoSetParameter_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoSetZeroPressure_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoSetZeroPressure_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoStartSetVacuum_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoStartSetVacuum_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoStopSetVacuum_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoStopSetVacuum_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoSampling_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoSampling_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoStartDispensing_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoStartDispensing_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoStopDispensing_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoStopDispensing_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoResetDispenserCounter_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoResetDispenserCounter_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoTest_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID);


void __RPC_STUB ITcpManager_DoTest_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoGetCurrentState_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [out] */ BYTE __RPC_FAR *pState,
    /* [out] */ BYTE __RPC_FAR *pError,
    /* [out] */ long __RPC_FAR *pPressure,
    /* [out] */ WORD __RPC_FAR *pFluidValue,
    /* [out] */ DWORD __RPC_FAR *pDispCount,
    /* [out] */ long __RPC_FAR *pRefPressure,
    /* [out] */ long __RPC_FAR *pVacRef,
	/* [out] */ WORD __RPC_FAR *pPressControlCount);


void __RPC_STUB ITcpManager_DoGetCurrentState_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetCurrentState_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [out] */ BYTE __RPC_FAR *pState,
    /* [out] */ BYTE __RPC_FAR *pError,
    /* [out] */ long __RPC_FAR *pPressure,
    /* [out] */ WORD __RPC_FAR *pFluidValue,
    /* [out] */ DWORD __RPC_FAR *pDispCount);


void __RPC_STUB ITcpManager_GetCurrentState_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoGetSysParameter_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [retval][out] */ VARIANT __RPC_FAR *pData);


void __RPC_STUB ITcpManager_DoGetSysParameter_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoSetSysParameter_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ VARIANT vData);


void __RPC_STUB ITcpManager_DoSetSysParameter_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_DoResetError_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ WORD wErrorMask);


void __RPC_STUB ITcpManager_DoResetError_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetFirstBdID_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [retval][out] */ BYTE __RPC_FAR *iFirstBdID);


void __RPC_STUB ITcpManager_GetFirstBdID_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetLastBdID_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [retval][out] */ BYTE __RPC_FAR *iLastBdID);


void __RPC_STUB ITcpManager_GetLastBdID_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetPrevBdID_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBDID,
    /* [retval][out] */ BYTE __RPC_FAR *iPrevBdID);


void __RPC_STUB ITcpManager_GetPrevBdID_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_GetNextBdID_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBDID,
    /* [retval][out] */ BYTE __RPC_FAR *iNextBdID);


void __RPC_STUB ITcpManager_GetNextBdID_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_SetCornerControl_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ VARIANT vParam);


void __RPC_STUB ITcpManager_SetCornerControl_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);


/* [helpstring][id] */ HRESULT STDMETHODCALLTYPE ITcpManager_SetCornerProfile_Proxy( 
    ITcpManager __RPC_FAR * This,
    /* [in] */ BYTE iBdID,
    /* [in] */ BYTE iCornerNo,
    /* [in] */ VARIANT vData);


void __RPC_STUB ITcpManager_SetCornerProfile_Stub(
    IRpcStubBuffer *This,
    IRpcChannelBuffer *_pRpcChannelBuffer,
    PRPC_MESSAGE _pRpcMessage,
    DWORD *_pdwStubPhase);



#endif 	/* __ITcpManager_INTERFACE_DEFINED__ */



#ifndef __COMDISPENSERLib_LIBRARY_DEFINED__
#define __COMDISPENSERLib_LIBRARY_DEFINED__

/* library COMDISPENSERLib */
/* [helpstring][version][uuid] */ 


EXTERN_C const IID LIBID_COMDISPENSERLib;

EXTERN_C const CLSID CLSID_TcpManager;

#ifdef __cplusplus

class DECLSPEC_UUID("356622A7-9BAF-4548-B327-48A201EADB0B")
TcpManager;
#endif
#endif /* __COMDISPENSERLib_LIBRARY_DEFINED__ */

/* Additional Prototypes for ALL interfaces */

unsigned long             __RPC_USER  VARIANT_UserSize(     unsigned long __RPC_FAR *, unsigned long            , VARIANT __RPC_FAR * ); 
unsigned char __RPC_FAR * __RPC_USER  VARIANT_UserMarshal(  unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, VARIANT __RPC_FAR * ); 
unsigned char __RPC_FAR * __RPC_USER  VARIANT_UserUnmarshal(unsigned long __RPC_FAR *, unsigned char __RPC_FAR *, VARIANT __RPC_FAR * ); 
void                      __RPC_USER  VARIANT_UserFree(     unsigned long __RPC_FAR *, VARIANT __RPC_FAR * ); 

/* end of Additional Prototypes */

#ifdef __cplusplus
}
#endif

#endif
