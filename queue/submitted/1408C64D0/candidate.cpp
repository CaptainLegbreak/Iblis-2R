void sub_00000001408778D0(void* pSelf, void* pA, int nB, int nC);   // 0x00000001408778D0

// 0x00000001408C64D0
void sub_00000001408C64D0(void* pThis, void** ppA, int* pB, int* pC)
{
    sub_00000001408778D0((char*)pThis + 8, *ppA, *pB, *pC);
}
