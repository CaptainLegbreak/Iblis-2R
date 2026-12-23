struct Allocator_140CAA970
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141793EA0[];   // 0x0000000141793EA0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140CAA970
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
struct Object_140CAA970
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
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* a1B0[2];                          // 0x1B0
    String_140CAA970 t1C0;                  // 0x1C0
    bool b1E8;                              // 0x1E8
    bool b1E9;                              // 0x1E9
    char unk0x1EA[0x1EC - 0x1EA];
    int n1EC;                               // 0x1EC
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
    void* p200;                             // 0x200
    int n208;                               // 0x208
    int n20C;                               // 0x20C
    int n210;                               // 0x210
    int n214;                               // 0x214
    char unk0x218[0x258 - 0x218];
    void* p258;                             // 0x258
    bool b260;                              // 0x260
    char unk0x261[0x268 - 0x261];
    unsigned long long n268;                // 0x268
    void* p270;                             // 0x270
    void* p278;                             // 0x278
    float f280;                             // 0x280
    char unk0x284[0x288 - 0x284];
    unsigned long long n288;                // 0x288
    void* p290;                             // 0x290
    void* p298;                             // 0x298
    float f2A0;                             // 0x2A0
    char unk0x2A4[0x2A8 - 0x2A4];
    bool b2A8;                              // 0x2A8
    char unk0x2A9[0x2B0 - 0x2A9];
    int n2B0;                               // 0x2B0
    char unk0x2B4[0x2B8 - 0x2B4];
    int n2B8;                               // 0x2B8
    char unk0x2BC[0x2C0 - 0x2BC];
    void* p2C0;                             // 0x2C0
    char unk0x2C8[0x2F0 - 0x2C8];
    bool b2F0;                              // 0x2F0
    char unk0x2F1[0x2F8 - 0x2F1];
    void* p2F8;                             // 0x2F8
};
#pragma pack(pop)

inline Object_140CAA970* Construct_140CAA970(Object_140CAA970* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141793EA0;
    pThis->p198 = 0;
    pThis->p1A0 = 0;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p1A8 = 0;
    memset(pThis->a1B0, 0, sizeof(pThis->a1B0));
    pThis->t1C0.Init();
    pThis->b1E8 = false;
    pThis->b1E9 = false;
    pThis->n1EC = 0;
    pThis->p1F0 = 0;
    pThis->p1F8 = 0;
    pThis->p200 = 0;
    pThis->n208 = 8;
    pThis->n20C = 9;
    pThis->n210 = 95;
    pThis->n214 = 135;
    pThis->p258 = 0;
    pThis->b260 = false;
    pThis->n268 = 0x8ull;
    pThis->p278 = 0;
    pThis->p270 = 0;
    pThis->f280 = 1.0f;
    pThis->n288 = 0x8ull;
    pThis->p298 = 0;
    pThis->p290 = 0;
    pThis->f2A0 = 1.0f;
    pThis->b2A8 = true;
    pThis->n2B0 = 0;
    pThis->n2B8 = 0;
    pThis->p2C0 = 0;
    pThis->b2F0 = false;
    pThis->p2F8 = 0;
    return pThis;
}

// Allocates the 0x300-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CAA970
Object_140CAA970* sub_0000000140CAA970(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CAA970*>((char*)&g_0000000141A87F18)->Alloc(0x300, 4);
    return pMemory ? Construct_140CAA970((Object_140CAA970*)pMemory, pFirst, pSecond) : 0;
}
