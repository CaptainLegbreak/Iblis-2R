struct Object_140666EE0;
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0
extern void* g_000000014173D550[];   // 0x000000014173D550

struct Object_140657920
{
    void** pVTable;                         // 0x00
    char unk0x08[0x80];
    bool b88;                               // 0x88
    void* p90;                              // 0x90
    char* pText;                            // 0x98
    unsigned long long nTextSize;           // 0xA0
    unsigned long long nTextCapacity;       // 0xA8
    char aTextInline[0x10];                 // 0xB0
    void* pC0;                              // 0xC0
    bool bC8;                               // 0xC8
    bool bC9;                               // 0xC9
    float fCC;                              // 0xCC
};

// Constructs the base part, then sets the vtable, an empty string and the defaults.
// 0x0000000140657920
Object_140657920* sub_0000000140657920(Object_140657920* pThis, void* pArg1, void* pArg2)
{
    ((void*)sub_0000000140666EE0((Object_140666EE0*)pThis, (const char*)pArg1, pArg2));
    pThis->b88 = true;
    pThis->p90 = nullptr;
    pThis->pVTable = g_000000014173D550;
    pThis->nTextSize = 0;
    pThis->pText = pThis->aTextInline;
    pThis->nTextCapacity = 0x800000000000000F;
    pThis->pText[0] = '\0';
    pThis->pC0 = nullptr;
    pThis->bC8 = false;
    pThis->bC9 = false;
    pThis->fCC = 0.2f;
    return pThis;
}
