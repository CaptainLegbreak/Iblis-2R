struct Allocator_1401A2100
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416345C8[];   // 0x00000001416345C8
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1401A2100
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
struct Object_1401A2100
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168;                               // 0x168
    bool b16C;                              // 0x16C
    bool b16D;                              // 0x16D
    bool b16E;                              // 0x16E
    char unk0x16F[0x170 - 0x16F];
    String_1401A2100 t170;                  // 0x170
    String_1401A2100 t198;                  // 0x198
};
#pragma pack(pop)

inline Object_1401A2100* Construct_1401A2100(Object_1401A2100* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416345C8;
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
// 0x00000001401A2100
Object_1401A2100* sub_00000001401A2100(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401A2100*>((char*)&g_0000000141998D18)->Alloc(0x1C0, 4);
    return pMemory ? Construct_1401A2100((Object_1401A2100*)pMemory, pFirst, pSecond) : 0;
}
