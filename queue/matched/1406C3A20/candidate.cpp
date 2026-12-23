struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141746540[];   // 0x0000000141746540
struct Object_140666EE0;
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0
void* Control_1406B9CE0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001402256E0
struct Object_1406C3A20
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];
    void* p88;                              // 0x088
    bool b90;                               // 0x090
    bool b91;                               // 0x091
    char unk0x092[0xA0 - 0x92];
    bool bA0;                               // 0x0A0
    char unk0x0A1[0xB0 - 0xA1];
    bool bB0;                               // 0x0B0
    char unk0x0B1[0xB8 - 0xB1];
    int nB8;                                // 0x0B8
    char unk0x0BC[0xC0 - 0xBC];
    void* pC0;                              // 0x0C0
    void* pC8;                              // 0x0C8
    void* pD0;                              // 0x0D0
    void* pD8;                              // 0x0D8
    void* pE0;                              // 0x0E0
    void* pE8;                              // 0x0E8
    bool bF0;                               // 0x0F0
    char unk0x0F1[0xF8 - 0xF1];
    int nF8;                                // 0x0F8
    int nFC;                                // 0x0FC
    char tSubtitle[0x230];                  // 0x100
    char tHoldToSkip[0x230];                // 0x330
    bool b560;                              // 0x560
    bool b561;                              // 0x561
    bool b562;                              // 0x562
};
inline Object_1406C3A20* Construct_1406C3A20(Object_1406C3A20* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140666EE0(reinterpret_cast<Object_140666EE0*>(pThis), static_cast<const char*>(pFirst), pSecond);
    pThis->pVtbl = g_0000000141746540;
    pThis->p88 = 0;
    pThis->b90 = false;
    pThis->b91 = true;
    pThis->bA0 = false;
    pThis->bB0 = false;
    pThis->nB8 = 0;
    pThis->pC0 = 0;
    pThis->pC8 = 0;
    pThis->pD0 = 0;
    pThis->pD8 = 0;
    pThis->pE0 = 0;
    pThis->pE8 = 0;
    pThis->bF0 = true;
    pThis->nF8 = 0;
    pThis->nFC = 5000;
    Control_1406B9CE0(pThis->tSubtitle, (void*)"Subtitle", pThis);
    Control_1406B9CE0(pThis->tHoldToSkip, (void*)"HoldToSkip", pThis);
    pThis->b560 = false;
    pThis->b561 = false;
    pThis->b562 = false;
    return pThis;
}

// Allocates and constructs a 0x568-byte object from the shared allocator: the named base, cleared fields and the subtitle
// and skip prompt controls. Returns null when the allocation fails.
// 0x00000001406C3A20
Object_1406C3A20* sub_00000001406C3A20(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(0x568, 4);
    return pMemory ? Construct_1406C3A20((Object_1406C3A20*)pMemory, pFirst, pSecond) : 0;
}
