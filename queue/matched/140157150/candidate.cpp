struct Allocator_140157150
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141632030[];   // 0x0000000141632030
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140157150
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
struct Object_140157150
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    String_140157150 t180;                  // 0x180
    String_140157150 t1A8;                  // 0x1A8
};
#pragma pack(pop)

inline Object_140157150* Construct_140157150(Object_140157150* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141632030;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->t180.Init();
    pThis->t1A8.Init();
    return pThis;
}

// Allocates the 0x1D0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140157150
Object_140157150* sub_0000000140157150(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140157150*>((char*)&g_0000000141998D18)->Alloc(0x1D0, 4);
    return pMemory ? Construct_140157150((Object_140157150*)pMemory, pFirst, pSecond) : 0;
}
