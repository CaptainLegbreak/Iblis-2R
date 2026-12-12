struct Inner_140936C20 { char pad[0x10]; char aData[1]; };
struct Obj_140936C20 { char pad[0x604]; int nValue; };
void sub_0000000140EE8F80(void* pDst, void* pSrc, int* pValue); // 0x0000000140EE8F80

// 0x0000000140936C20
void sub_0000000140936C20(Obj_140936C20* pObj, void* pUnused, Inner_140936C20* pA, Inner_140936C20* pB)
{
    int nValue = pObj->nValue;
    sub_0000000140EE8F80(pA->aData, pB->aData, &nValue);
}
