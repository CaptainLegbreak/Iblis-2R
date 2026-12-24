extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Object_1405F75A0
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

Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0

struct IAllocator_140605050
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416B0980[];   // 0x00000001416B0980

struct Triple_140CB4780
{
    int nFirst;
    int nSecond;
    int nThird;
};

#pragma pack(push, 4)
struct Object_140CB4780
{
    Object_1405F75A0 tBase;                 // 0x00
    int n88;                                // 0x88
    void* p8C;                              // 0x8C (unaligned: the class is packed to 4)
    int n94;                                // 0x94
    void* p98;                              // 0x98
    void* pA0;                              // 0xA0
    void* pA8;                              // 0xA8
    volatile bool bB0;                      // 0xB0
    char padB1[7];
    bool bB8;                               // 0xB8
    char padB9[7];
    void* pC0;                              // 0xC0
};
#pragma pack(pop)

inline Object_140CB4780* Construct_140CB4780(Object_140CB4780* pThis, const char* szName, void* pOwner)
{
    ((void*)sub_00000001405F75A0((Object_1405F75A0*)&pThis->tBase, (const char*)((void*)szName), pOwner));
    pThis->tBase.pVtbl = g_00000001416B0980;
    pThis->n88 = 0;
    memset(&pThis->p8C, 0, 12);
    pThis->p98 = 0;
    pThis->pA0 = 0;
    pThis->pA8 = 0;
    pThis->bB8 = false;
    pThis->pC0 = 0;
    pThis->bB0 = true;
    return pThis;
}

// Allocates and constructs a 0xC8-byte object from the shared allocator on the named base. Returns null when the
// allocation fails.
// 0x0000000140CB4780
Object_140CB4780* sub_0000000140CB4780(void* pUnused, const char* szName, void* pOwner)
{
    Object_140CB4780* pObject = (Object_140CB4780*)reinterpret_cast<IAllocator_140605050*>((char*)&g_0000000141998D18)->Alloc(sizeof(Object_140CB4780), 4);
    return pObject ? Construct_140CB4780(pObject, szName, pOwner) : 0;
}
