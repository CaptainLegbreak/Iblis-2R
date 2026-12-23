void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs the factories that construct this base pass two arguments in registers; 15 other units declare it so

struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141796570[];   // 0x0000000141796570

// A string with a 16-byte inline buffer (top bit of the capacity: storage not owned).
struct String_140CC5BD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};

struct Object_140CC5BD0
{
    const void* pVtbl;                      // 0x000
    char aBase[0x198];                      // 0x008
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    String_140CC5BD0 tName;                 // 0x1B8
};

inline Object_140CC5BD0* Construct_140CC5BD0(Object_140CC5BD0* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140190540(pThis, pFirst, pSecond);
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->pVtbl = g_0000000141796570;
    pThis->tName.nSize = 0;
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->tName.nCapacity = 0x800000000000000Full;
    pThis->tName.pData[0] = 0;
    return pThis;
}

// Allocates and constructs a 0x1E0-byte object from the shared allocator: the base, three cleared pointers and an
// empty name. Returns null when the allocation fails.
// 0x0000000140CC5BD0
Object_140CC5BD0* sub_0000000140CC5BD0(void* pUnused, void* pFirst, void* pSecond)
{
    Object_140CC5BD0* pObject = (Object_140CC5BD0*)reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(sizeof(Object_140CC5BD0), 4);
    return pObject ? Construct_140CC5BD0(pObject, pFirst, pSecond) : 0;
}
