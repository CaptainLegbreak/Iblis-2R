typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new[](size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Allocator_14019C350
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* const g_00000001417208D0[];   // 0x00000001417208D0
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();   // 0x000000014005EF60
};

struct Object_1401E79E0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    InlineString16 aTexts[5];               // 0x178
    float f240;                             // 0x240
    int n244;                               // 0x244
    void* p248;                             // 0x248
    void* p250;                             // 0x250
    void* p258;                             // 0x258
    unsigned char b260;                     // 0x260
    char unk0x261[7];
    void* p268;                             // 0x268
    unsigned char b270;                     // 0x270
    char unk0x271[0x2A0 - 0x271];
    void* p2A0;                             // 0x2A0
    unsigned char b2A8;                     // 0x2A8
    char unk0x2A9[7];
};

inline Object_1401E79E0* Construct_1401E79E0(Object_1401E79E0* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = (const char*)g_00000001417208D0;
    pThis->p168 = 0;
    pThis->p170 = 0;
    new (pThis->aTexts) InlineString16[5];
    pThis->f240 = 0.33f;
    pThis->n244 = 3;
    pThis->p248 = 0;
    pThis->p250 = 0;
    pThis->p258 = 0;
    pThis->b260 = 5;
    pThis->p268 = 0;
    pThis->b270 = 1;
    pThis->p2A0 = 0;
    pThis->b2A8 = 1;
    return pThis;
}

// Allocates the 0x2B0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members, five empty strings among them. Null when the allocation fails.
// 0x00000001401E79E0
Object_1401E79E0* sub_00000001401E79E0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14019C350*>((char*)&g_0000000141A87F18)->Alloc(0x2B0, 4);
    return pMemory ? Construct_1401E79E0((Object_1401E79E0*)pMemory, pFirst, pSecond) : 0;
}
