struct Allocator_140D0ECA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179C030[];   // 0x000000014179C030
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140D0ECA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_140D0ECA0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    String_140D0ECA0 t168;                  // 0x168
    char unk0x190[0x1B8 - 0x190];
    int n1B8;                               // 0x1B8
    char unk0x1BC[0x1C0 - 0x1BC];
    String_140D0ECA0 t1C0;                  // 0x1C0
    char unk0x1E8[0x210 - 0x1E8];
    void* p210;                             // 0x210
    void* p218;                             // 0x218
    float f220;                             // 0x220
    int n224;                               // 0x224
    void* p228;                             // 0x228
    void* p230;                             // 0x230
    void* p238;                             // 0x238
    bool b240;                              // 0x240
    char unk0x241[0x248 - 0x241];
    void* p248;                             // 0x248
    void* p250;                             // 0x250
    void* p258;                             // 0x258
    void* p260;                             // 0x260
    void* p268;                             // 0x268
    void* p270;                             // 0x270
    void* p278;                             // 0x278
};
#pragma pack(pop)

inline Object_140D0ECA0* Construct_140D0ECA0(Object_140D0ECA0* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014179C030;
    pThis->t168.Init();
    pThis->n1B8 = 0;
    pThis->t1C0.Init();
    pThis->p210 = 0;
    pThis->p218 = 0;
    pThis->f220 = 1.0f;
    pThis->n224 = 0;
    pThis->p228 = 0;
    pThis->p230 = 0;
    pThis->p238 = 0;
    pThis->b240 = false;
    pThis->p248 = 0;
    pThis->p250 = 0;
    pThis->p258 = 0;
    pThis->p260 = 0;
    pThis->p268 = 0;
    pThis->p270 = 0;
    pThis->p278 = 0;
    return pThis;
}

// Allocates the 0x280-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140D0ECA0
Object_140D0ECA0* sub_0000000140D0ECA0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140D0ECA0*>((char*)&g_0000000141A87F18)->Alloc(0x280, 4);
    return pMemory ? Construct_140D0ECA0((Object_140D0ECA0*)pMemory, pFirst, pSecond) : 0;
}
