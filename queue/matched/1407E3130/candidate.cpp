// Source by chat 2r-mkh0 (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
extern "C" long _InterlockedExchangeAdd(volatile long*,long);
extern "C" long _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedExchangeAdd,_InterlockedIncrement)
struct Shared_0000000140614050 { virtual void Destroy(int); volatile long nRefs; };
struct String_1407E4900 { Shared_0000000140614050* pShared; };
struct View_1407E3130 { const char* pText; int nLength; };
String_1407E4900* sub_00000001407E4980(String_1407E4900*,const char*,int); // 0x00000001407E4980
// iblis: differs the target consumes the returned out-pointer in rax immediately after this constructor-like call.
typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void*,int); // 0x00000001407E3030
// iblis: differs called with the free-hook memory/flags convention, as in verified140614050.
// 0x00000001407E3130
String_1407E4900* sub_00000001407E3130(View_1407E3130* pView,String_1407E4900* pOut)
{
 if(!pView->nLength) { pOut->pShared=nullptr; return pOut; }
 String_1407E4900 temporary;
 pOut->pShared=sub_00000001407E4980(&temporary,pView->pText,pView->nLength)->pShared;
 if(pOut->pShared) _InterlockedIncrement(&pOut->pShared->nRefs);
 Shared_0000000140614050* pShared=temporary.pShared;
 if(pShared && _InterlockedExchangeAdd(&pShared->nRefs,-1)==1) {
  pShared->Destroy(0);
  if(g_0000000141DE7278) g_0000000141DE7278(pShared,0); else sub_00000001407E3030(pShared,0);
 }
 return pOut;
}
