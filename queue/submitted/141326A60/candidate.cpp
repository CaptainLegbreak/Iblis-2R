extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F7960[];   // 0x00000001417F7960

struct Object_0000000141326A60 { void** pVtable; void* pFirst; void* pSecond; void* pThird; };

// 0x0000000141326A60
Object_0000000141326A60* sub_0000000141326A60(Object_0000000141326A60* pThis, Object_0000000141326A60* pMoved)
{
    pMoved->pVtable = g_0000000141717548;
    pMoved->pFirst = pThis->pFirst;
    pMoved->pSecond = pThis->pSecond;
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pMoved->pThird = pThis->pThird;
    pMoved->pVtable = g_00000001417F7960;
    return pMoved;
}
