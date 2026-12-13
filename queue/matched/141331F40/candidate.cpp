struct Obj_141331F40 { void* vtbl; void* pTarget; };
void sub_0000000141331440(void* pTarget, void* pA, int nB, int nC);   // 0x0000000141331440

// 0x0000000141331F40
void sub_0000000141331F40(Obj_141331F40* pThis, void** ppA, int* pB, int* pC)
{
    sub_0000000141331440(pThis->pTarget, *ppA, *pB, *pC);
}
