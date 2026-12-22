#include <new>
struct Allocator_1406C7010
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014171FB28[];   // 0x000000014171FB28
extern void* g_00000001417468D0[];   // 0x00000001417468D0

struct Object_140666EE0;
Object_140666EE0* sub_0000000140666EE0(Object_140666EE0* pThis, const char* szName, void* pOwner);   // 0x0000000140666EE0
void* sub_00000001401F2170(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401F2170

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1406C7010
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Member_1406C7010
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x108 - 0x8];
    String_1406C7010 t108;                  // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138

    Member_1406C7010(void* pFirst, void* pSecond)
    {
        sub_00000001401F2170(this, pFirst, pSecond);
        pVtbl = g_000000014171FB28;
        t108.Init();
        p130 = 0;
        p138 = 0;
    }
};

struct Object_1406C7010
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];
    void* p88;                              // 0x088
    int n90;                                // 0x090
    float f94;                              // 0x094
    float f98;                              // 0x098
    float f9C;                              // 0x09C
    float fA0;                              // 0x0A0
    float fA4;                              // 0x0A4
    bool bA8;                               // 0x0A8
    char unkA9[0xB0 - 0xA9];
    Member_1406C7010 tIndicator;            // 0x0B0
};
#pragma pack(pop)

inline Object_1406C7010* Construct_1406C7010(Object_1406C7010* pThis, const char* szName, void* pOwner)
{
    sub_0000000140666EE0((Object_140666EE0*)pThis, szName, pOwner);
    pThis->pVtbl = g_00000001417468D0;
    pThis->p88 = 0;
    pThis->n90 = 0;
    pThis->f94 = 1.0f;
    pThis->f98 = 0.0f;
    pThis->f9C = 0.0f;
    pThis->fA0 = 0.0f;
    pThis->fA4 = 0.0f;
    pThis->bA8 = false;
    Member_1406C7010* pMember = &pThis->tIndicator;
    new (pMember) Member_1406C7010((void*)"Indicator", pThis);
    return pThis;
}

// Allocates the 0x1F0-byte indicator widget from the shared allocator and constructs it with its "Indicator" child.
// Null when the allocation fails.
// 0x00000001406C7010
Object_1406C7010* sub_00000001406C7010(void* pUnused, const char* szName, void* pOwner)
{
    void* pMemory = reinterpret_cast<Allocator_1406C7010*>(g_0000000141A87F18)->Alloc(0x1F0, 4);
    return pMemory ? Construct_1406C7010((Object_1406C7010*)pMemory, szName, pOwner) : 0;
}
