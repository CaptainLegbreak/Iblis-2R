struct Allocator_140CE3360
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141798940[];   // 0x0000000141798940
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_140CE3360
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    bool b1A0;                              // 0x1A0
    bool b1A1;                              // 0x1A1
    char unk0x1A2[0x1A8 - 0x1A2];
    void* p1A8;                             // 0x1A8
    void* a1B0[4];                          // 0x1B0
    int a1D0[2];                            // 0x1D0
    unsigned long long n1D8;                // 0x1D8
    void* p1E0;                             // 0x1E0
    void* p1E8;                             // 0x1E8
    float f1F0;                             // 0x1F0
    char unk0x1F4[0x1F8 - 0x1F4];
    void* p1F8;                             // 0x1F8
    void* p200;                             // 0x200
    void* p208;                             // 0x208
    void* p210;                             // 0x210
    void* p218;                             // 0x218
    void* p220;                             // 0x220
    void* p228;                             // 0x228
    void* p230;                             // 0x230
    void* p238;                             // 0x238
    void* p240;                             // 0x240
    void* p248;                             // 0x248
    void* p250;                             // 0x250
    void* p258;                             // 0x258
    void* p260;                             // 0x260
    void* p268;                             // 0x268
    void* p270;                             // 0x270
    void* p278;                             // 0x278
    void* p280;                             // 0x280
    void* p288;                             // 0x288
    void* p290;                             // 0x290
    void* p298;                             // 0x298
};
#pragma pack(pop)

inline Object_140CE3360* Construct_140CE3360(Object_140CE3360* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->b1A0 = false;
    pThis->b1A1 = true;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->pVtbl = g_0000000141798940;
    pThis->p1A8 = 0;
    memset(pThis->a1B0, 0, sizeof(pThis->a1B0));
    memset(pThis->a1D0, 0, sizeof(pThis->a1D0));
    pThis->p1E8 = 0;
    pThis->p1E0 = 0;
    pThis->p1F8 = 0;
    pThis->p200 = 0;
    pThis->p208 = 0;
    pThis->p210 = 0;
    pThis->p218 = 0;
    pThis->p220 = 0;
    pThis->p228 = 0;
    pThis->p230 = 0;
    pThis->p238 = 0;
    pThis->p240 = 0;
    pThis->p248 = 0;
    pThis->p250 = 0;
    pThis->p258 = 0;
    pThis->p260 = 0;
    pThis->p268 = 0;
    pThis->p270 = 0;
    pThis->p278 = 0;
    pThis->p280 = 0;
    pThis->p288 = 0;
    pThis->p290 = 0;
    pThis->p298 = 0;
    pThis->n1D8 = 0x8ull;
    pThis->f1F0 = 1.0f;
    return pThis;
}

// Allocates the 0x2A0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CE3360
Object_140CE3360* sub_0000000140CE3360(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CE3360*>((char*)&g_0000000141A87F18)->Alloc(0x2A0, 4);
    return pMemory ? Construct_140CE3360((Object_140CE3360*)pMemory, pFirst, pSecond) : 0;
}
