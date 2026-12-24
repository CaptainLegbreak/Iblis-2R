struct Allocator_140C910F0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AF220[];   // 0x00000001416AF220
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140C910F0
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
struct Object_140C910F0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    int n170;                               // 0x170
    char unk0x174[0x178 - 0x174];
    String_140C910F0 t178;                  // 0x178
};
#pragma pack(pop)

inline Object_140C910F0* Construct_140C910F0(Object_140C910F0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416AF220;
    pThis->p168 = 0;
    pThis->n170 = 10;
    pThis->t178.Init();
    return pThis;
}

// Allocates the 0x1A0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140C910F0
Object_140C910F0* sub_0000000140C910F0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C910F0*>((char*)&g_0000000141998D18)->Alloc(0x1A0, 4);
    return pMemory ? Construct_140C910F0((Object_140C910F0*)pMemory, pFirst, pSecond) : 0;
}
