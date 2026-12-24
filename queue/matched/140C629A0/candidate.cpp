struct Allocator_140C629A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AB238[];   // 0x00000001416AB238
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the constructor, called here as a function that gives the object back

#pragma pack(push, 4)
struct Object_140C629A0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x160 - 0x8];
    void* p168;                             // 0x160
    void* p170;                             // 0x168
    void* p178;                             // 0x170
    void* p180;                             // 0x178
    void* p188;                             // 0x180
    void* p190;                             // 0x188
    void* p198;                             // 0x190
    bool b1A0;                              // 0x198
    bool b1A1;                              // 0x199
    char unk0x1A2[0x1A0 - 0x19A];
    void* p1A8;                             // 0x1A0
    void* a1B0[4];                          // 0x1A8
    int a1D0[2];                            // 0x1C8
    unsigned long long n1D8;                // 0x1D0
    void* p1E0;                             // 0x1D8
    void* p1E8;                             // 0x1E0
    float f1F0;                             // 0x1E8
    char unk0x1F4[0x1F0 - 0x1EC];
    void* p1F8;                             // 0x1F0
    void* p200;                             // 0x1F8
    void* p208;                             // 0x200
    void* p210;                             // 0x208
    void* p218;                             // 0x210
    void* p220;                             // 0x218
    void* p228;                             // 0x220
    void* p230;                             // 0x228
    void* p238;                             // 0x230
    void* p240;                             // 0x238
    void* p248;                             // 0x240
    void* p250;                             // 0x248
    void* p258;                             // 0x250
    void* p260;                             // 0x258
    void* p268;                             // 0x260
    void* p270;                             // 0x268
    void* p278;                             // 0x270
    void* p280;                             // 0x278
    void* p288;                             // 0x280
    void* p290;                             // 0x288
    void* p298;                             // 0x290
};
#pragma pack(pop)

inline Object_140C629A0* Construct_140C629A0(Object_140C629A0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->b1A0 = false;
    pThis->b1A1 = true;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->pVtbl = g_00000001416AB238;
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
// 0x0000000140C629A0
Object_140C629A0* sub_0000000140C629A0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C629A0*>((char*)&g_0000000141998D18)->Alloc(0x298, 4);
    return pMemory ? Construct_140C629A0((Object_140C629A0*)pMemory, pFirst, pSecond) : 0;
}
