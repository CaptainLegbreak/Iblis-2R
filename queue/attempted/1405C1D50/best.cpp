struct Callback_1405C1D50{void(*pFn)(void*,void*,int);void* pContext;};
struct Object_1405C1D50{char unk0[80];Callback_1405C1D50* pBegin;Callback_1405C1D50* pEnd;};
void sub_00000001401B5B40(void*,const int*,const int*); // 0x00000001401B5B40
// 0x00000001405C1D50
void sub_00000001405C1D50(Object_1405C1D50* pThis,void* pArg,const int* pBegin,const int* pEnd)
{
 if(pThis->pBegin!=pThis->pEnd){for(const int* pId=pBegin;pId!=pEnd;++pId){int nId=*pId;Callback_1405C1D50* pFirst=pThis->pBegin;Callback_1405C1D50* pLast=pThis->pEnd;for(;pFirst!=pLast;++pFirst)pFirst->pFn(pFirst->pContext,pArg,nId);}}
 sub_00000001401B5B40(pThis,pBegin,pEnd);
}
