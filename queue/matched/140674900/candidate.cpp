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
extern void* g_000000014173F178[];   // 0x000000014173F178

struct Object_140674900
{
    Object_140666EE0 tBase;                 // 0x00
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    int n90;                                // 0x90
    float f94;                              // 0x94
    float f98;                              // 0x98
    int n9C;                                // 0x9C
    int nA0;                                // 0xA0
    int nA4;                                // 0xA4
    bool bA8;                               // 0xA8
};

inline Object_140674900* Construct_140674900(Object_140674900* pThis, const char* szName, void* pOwner)
{
    ((void*)sub_0000000140666EE0((Object_140666EE0*)&pThis->tBase, (const char*)((void*)szName), pOwner));
    pThis->tBase.pVtbl = g_000000014173F178;
    pThis->n88 = 0;
    pThis->n8C = 0;
    pThis->n90 = 0;
    pThis->f94 = 1.0f;
    pThis->f98 = 0.0f;
    pThis->n9C = 0;
    pThis->nA0 = 0;
    pThis->nA4 = 0;
    pThis->bA8 = false;
    return pThis;
}

// Allocates and constructs a 0xB0-byte object from the shared allocator: the named base, then its own fields
// cleared, with a scale of 1. Returns null when the allocation fails.
// 0x0000000140674900
Object_140674900* sub_0000000140674900(void* pUnused, const char* szName, void* pOwner)
{
    Object_140674900* pObject = (Object_140674900*)reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(sizeof(Object_140674900), 4);
    return pObject ? Construct_140674900(pObject, szName, pOwner) : 0;
}
