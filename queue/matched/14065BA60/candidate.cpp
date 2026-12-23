#include <string.h>

struct Object_14066E350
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

void* sub_000000014066E350(void* pThis, void* szName, void* pOwner);   // 0x000000014066E350

struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014173D878[];   // 0x000000014173D878

void sub_000000014009A9A0(void* pMember);   // 0x000000014009A9A0

struct Range_14065BA60
{
    void* p00;
    void* p08;
};

struct Object_14065BA60
{
    Object_14066E350 tBase;                 // 0x000
    char unk0x088[0x168 - 0x88];
    Range_14065BA60 t168;                   // 0x168
    Range_14065BA60 t178;                   // 0x178
    char a188[0xD0];                        // 0x188
    char a258[0x4B0 - 0x258];               // 0x258
    float f4B0;                             // 0x4B0
    int n4B4;                               // 0x4B4
    int n4B8;                               // 0x4B8
    int n4BC;                               // 0x4BC
    int n4C0;                               // 0x4C0
};

inline Object_14065BA60* Construct_14065BA60(Object_14065BA60* pThis, const char* szName, void* pOwner)
{
    sub_000000014066E350(&pThis->tBase, (void*)szName, pOwner);
    pThis->tBase.pVtbl = g_000000014173D878;
    pThis->t168.p00 = 0;
    pThis->t168.p08 = 0;
    pThis->t178.p00 = 0;
    pThis->t178.p08 = 0;
    memset(pThis->a188, 0, sizeof(pThis->a188));
    sub_000000014009A9A0(pThis->a258);
    pThis->f4B0 = 0.5f;
    pThis->n4B4 = 0x12;
    pThis->n4B8 = 0x18;
    pThis->n4BC = 0x1E;
    pThis->n4C0 = 0x24;
    return pThis;
}

// Allocates and constructs a 0x4C8-byte object from the shared allocator: the named base, two cleared pointer pairs,
// a cleared block, the member at 0x258 and four size steps. Returns null when the allocation fails.
// 0x000000014065BA60
Object_14065BA60* sub_000000014065BA60(void* pUnused, const char* szName, void* pOwner)
{
    Object_14065BA60* pObject = (Object_14065BA60*)reinterpret_cast<IAllocator_140674900*>((char*)&g_0000000141A87F18)->Alloc(sizeof(Object_14065BA60), 4);
    return pObject ? Construct_14065BA60(pObject, szName, pOwner) : 0;
}
