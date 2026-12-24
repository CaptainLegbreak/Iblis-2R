struct Inner_1408C4A20 { char pad[0x10]; char aData[1]; };
struct Obj_1408C4A20 { char pad[0x344]; int nValue; };
void sub_0000000140E64C50(void* pDst, void* pSrc, int* pValue); // 0x0000000140E64C50

// 0x00000001408C4A20
void sub_00000001408C4A20(Obj_1408C4A20* pObj, void* pUnused, Inner_1408C4A20* pA, Inner_1408C4A20* pB)
{
    int nValue = pObj->nValue;
    sub_0000000140E64C50(pA->aData, pB->aData, &nValue);
}
