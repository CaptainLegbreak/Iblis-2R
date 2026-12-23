struct Object_140666EE0
{
    const void* pVtbl;                      // 0x00
    char aName[0x28];                       // 0x08
    void* pOwner;                           // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    float f80;                              // 0x80
};

Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0

struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141745870[];   // 0x0000000141745870

struct Object_1406BCE80
{
    Object_140666EE0 tBase;                 // 0x00
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    int n90;                                // 0x90
    int n94;                                // 0x94
    int nMinX;                              // 0x98
    int nMaxX;                              // 0x9C
    int nMinY;                              // 0xA0
    int nMaxY;                              // 0xA4
};

inline Object_1406BCE80* Construct_1406BCE80(Object_1406BCE80* pThis, const char* szName, void* pOwner)
{
    ((void*)sub_0000000140666EE0((Object_140666EE0*)&pThis->tBase, (const char*)((void*)szName), pOwner));
    pThis->tBase.pVtbl = g_0000000141745870;
    pThis->n88 = 0;
    pThis->n8C = 0;
    pThis->n90 = 0;
    pThis->n94 = 0;
    pThis->nMinX = (int)0x80000000;
    pThis->nMaxX = 0x7FFFFFFF;
    pThis->nMinY = (int)0x80000000;
    pThis->nMaxY = 0x7FFFFFFF;
    return pThis;
}

// Allocates and constructs a 0xA8-byte object from the shared allocator: the named base, then two cleared fields
// and two ranges set to the full int range. Returns null when the allocation fails.
// 0x00000001406BCE80
Object_1406BCE80* sub_00000001406BCE80(void* pUnused, const char* szName, void* pOwner)
{
    Object_1406BCE80* pObject = (Object_1406BCE80*)reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(sizeof(Object_1406BCE80), 4);
    return pObject ? Construct_1406BCE80(pObject, szName, pOwner) : 0;
}
