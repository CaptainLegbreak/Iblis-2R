struct Allocator_1401E4990
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141720818[];   // 0x0000000141720818
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1401E4990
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
struct Object_1401E4990
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168;                               // 0x168
    bool b16C;                              // 0x16C
    bool b16D;                              // 0x16D
    bool b16E;                              // 0x16E
    char unk0x16F[0x170 - 0x16F];
    String_1401E4990 t170;                  // 0x170
    String_1401E4990 t198;                  // 0x198
};
#pragma pack(pop)

inline Object_1401E4990* Construct_1401E4990(Object_1401E4990* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141720818;
    pThis->n168 = 0;
    pThis->b16C = false;
    pThis->b16D = false;
    pThis->b16E = false;
    pThis->t170.Init();
    pThis->t198.Init();
    return pThis;
}

// Allocates the 0x1C0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401E4990
Object_1401E4990* sub_00000001401E4990(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401E4990*>((char*)&g_0000000141A87F18)->Alloc(0x1C0, 4);
    return pMemory ? Construct_1401E4990((Object_1401E4990*)pMemory, pFirst, pSecond) : 0;
}
