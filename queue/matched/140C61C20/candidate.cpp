void* sub_00000001401597E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs the factories that construct this base pass two arguments in registers; 15 other units declare it so

struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AAE80[];   // 0x00000001416AAE80

// A string with a 16-byte inline buffer (top bit of the capacity: storage not owned).
struct String_140C61C20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
};

struct Object_140C61C20
{
    const void* pVtbl;                      // 0x000
    char aBase[0x198];                      // 0x008
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    String_140C61C20 tName;                 // 0x1C8
};

inline Object_140C61C20* Construct_140C61C20(Object_140C61C20* pThis, void* pFirst, void* pSecond)
{
    sub_00000001401597E0(pThis, pFirst, pSecond);
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    pThis->p1C0 = 0;
    pThis->tName.nSize = 0;
    pThis->tName.pData = pThis->tName.aBuffer;
    pThis->pVtbl = g_00000001416AAE80;
    pThis->tName.nCapacity = 0x800000000000000Full;
    pThis->tName.pData[0] = 0;
    return pThis;
}

// Allocates and constructs a 0x1F0-byte object from the shared allocator: the base, five cleared pointers and an
// empty name. Returns null when the allocation fails.
// 0x0000000140C61C20
Object_140C61C20* sub_0000000140C61C20(void* pUnused, void* pFirst, void* pSecond)
{
    Object_140C61C20* pObject = (Object_140C61C20*)reinterpret_cast<IAllocator_140605050*>((char*)&g_0000000141998D18)->Alloc(sizeof(Object_140C61C20), 4);
    return pObject ? Construct_140C61C20(pObject, pFirst, pSecond) : 0;
}
