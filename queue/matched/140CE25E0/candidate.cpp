void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs the factories that construct this base pass two arguments in registers; 15 other units declare it so

struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_00000001417984F8[];   // 0x00000001417984F8

// A string with a 16-byte inline buffer (top bit of the capacity: storage not owned).
struct String_140CE25E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};

struct Object_140CE25E0
{
    const void* pVtbl;                      // 0x000
    char aBase[0x198];                      // 0x008
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    String_140CE25E0 tName;                 // 0x1C8
};

inline Object_140CE25E0* Construct_140CE25E0(Object_140CE25E0* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140190540(pThis, pFirst, pSecond);
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    pThis->p1C0 = 0;
    pThis->tName.nSize = 0;
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->pVtbl = g_00000001417984F8;
    pThis->tName.nCapacity = 0x800000000000000Full;
    pThis->tName.pData[0] = 0;
    return pThis;
}

// Allocates and constructs a 0x1F0-byte object from the shared allocator: the base, five cleared pointers and an
// empty name. Returns null when the allocation fails.
// 0x0000000140CE25E0
Object_140CE25E0* sub_0000000140CE25E0(void* pUnused, void* pFirst, void* pSecond)
{
    Object_140CE25E0* pObject = (Object_140CE25E0*)reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(sizeof(Object_140CE25E0), 4);
    return pObject ? Construct_140CE25E0(pObject, pFirst, pSecond) : 0;
}
