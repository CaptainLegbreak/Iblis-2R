struct Allocator_1401DB470
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141720118[];   // 0x0000000141720118
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Base_140225C50(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401F2DD0

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1401DB470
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

    void InitDataFirst()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_1401DB470
{
    const void* pVtbl;
    char unk0x008[0x5D8 - 0x8];
    String_1401DB470 t5D8;                  // 0x5D8
    String_1401DB470 t600;                  // 0x600
    void* a628[2];                          // 0x628
    int a638[2];                            // 0x638
    void* p640;                             // 0x640
    void* p648;                             // 0x648
    void* p650;                             // 0x650
    void* p658;                             // 0x658
    void* a660[8];                          // 0x660
    bool b6A0;                              // 0x6A0
    char unk0x6A1[0x6A4 - 0x6A1];
    int n6A4;                               // 0x6A4
    float f6A8;                             // 0x6A8
    char unk0x6AC[0x6B0 - 0x6AC];
};
#pragma pack(pop)

inline Object_1401DB470* Construct_1401DB470(Object_1401DB470* pThis, void* pFirst, void* pSecond)
{ return [&]() -> Object_1401DB470* {
    Base_140225C50(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141720118;
    pThis->t5D8.Init();
    pThis->t600.InitDataFirst();
    memset(pThis->a628, 0, sizeof(pThis->a628));
    memset(pThis->a638, 0, sizeof(pThis->a638));
    pThis->p640 = 0;
    pThis->p648 = 0;
    pThis->p650 = 0;
    pThis->p658 = 0;
    memset(pThis->a660, 0, sizeof(pThis->a660));
    pThis->b6A0 = false;
    pThis->n6A4 = 0;
    pThis->f6A8 = 0.5f;
    return pThis;
}(); }

// Allocates the 0x6B0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401DB470
Object_1401DB470* sub_00000001401DB470(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401DB470*>((char*)&g_0000000141A87F18)->Alloc(0x6B0, 4);
    return pMemory ? Construct_1401DB470((Object_1401DB470*)pMemory, pFirst, pSecond) : 0;
}
