struct Allocator_140D00EF0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179A608[];   // 0x000000014179A608
void* Base_1406B8CB0(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066CA40

#pragma pack(push, 4)
struct Object_140D00EF0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0xA88 - 0x8];
    void* pA88;                             // 0xA88
    unsigned long long nA90;                // 0xA90
    unsigned long long nA98;                // 0xA98
    int nAA0;                               // 0xAA0
    int nAA4;                               // 0xAA4
    int nAA8;                               // 0xAA8
    int nAAC;                               // 0xAAC
    bool bAB0;                              // 0xAB0
    char unk0xAB1[0xAB4 - 0xAB1];
    int nAB4;                               // 0xAB4
    int nAB8;                               // 0xAB8
    char unk0xABC[0xAC0 - 0xABC];
    void* pAC0;                             // 0xAC0
};
#pragma pack(pop)

inline Object_140D00EF0* Construct_140D00EF0(Object_140D00EF0* pThis, void* pFirst, void* pSecond)
{
    Base_1406B8CB0(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014179A608;
    pThis->pA88 = 0;
    pThis->nA90 = 0x64ull;
    pThis->nA98 = 0x18ull;
    pThis->nAA0 = 25;
    pThis->nAA4 = 24;
    pThis->nAA8 = 26;
    pThis->nAAC = 2;
    pThis->bAB0 = false;
    pThis->nAB4 = -1;
    pThis->nAB8 = 0;
    pThis->pAC0 = 0;
    return pThis;
}

// Allocates the 0xAC8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140D00EF0
Object_140D00EF0* sub_0000000140D00EF0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140D00EF0*>((char*)&g_0000000141A87F18)->Alloc(0xAC8, 4);
    return pMemory ? Construct_140D00EF0((Object_140D00EF0*)pMemory, pFirst, pSecond) : 0;
}
