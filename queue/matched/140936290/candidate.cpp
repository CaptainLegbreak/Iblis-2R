struct Inner_140936290 { char pad[0x10]; char aData[1]; };
struct Obj_140936290 { char pad[0x344]; int nValue; };
void sub_0000000140EE8F80(void* pDst, void* pSrc, int* pValue); // 0x0000000140EE8F80

// 0x0000000140936290
void sub_0000000140936290(Obj_140936290* pObj, void* pUnused, Inner_140936290* pA, Inner_140936290* pB)
{
    int nValue = pObj->nValue;
    sub_0000000140EE8F80(pA->aData, pB->aData, &nValue);
}
