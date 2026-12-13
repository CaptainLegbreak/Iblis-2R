typedef int (*Callback_140E40D50)(void* a, void* b);
struct Obj_140E40D50 { char pad[0x10]; Callback_140E40D50 pfnCallback; void* pA; void* pB; int nFailed; };

// 0x0000000140E40D50
void sub_0000000140E40D50(Obj_140E40D50* pObj)
{
    if (pObj->pfnCallback)
        pObj->nFailed |= pObj->pfnCallback(pObj->pA, pObj->pB) == 0;
}
