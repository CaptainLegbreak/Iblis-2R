struct Callback_1405C1770{void(*pFn)(void*,void*,int);void* pContext;};
struct Object_1405C1770{char unk0[104];Callback_1405C1770* pBegin;Callback_1405C1770* pEnd;};
void sub_00000001401B5B40(void*,const int*,const int*); // 0x00000001401B5B40
// 0x00000001405C1770
void sub_00000001405C1770(Object_1405C1770* pThis,void* pArg,const int* pBegin,const int* pEnd)
{
 if(pThis->pBegin!=pThis->pEnd){for(const int* pId=pBegin;pId!=pEnd;++pId){int nId=*pId;Callback_1405C1770* pFirst=pThis->pBegin;Callback_1405C1770* pLast=pThis->pEnd;for(;pFirst!=pLast;++pFirst)pFirst->pFn(pFirst->pContext,pArg,nId);}}
 sub_00000001401B5B40(pThis,pBegin,pEnd);
}
