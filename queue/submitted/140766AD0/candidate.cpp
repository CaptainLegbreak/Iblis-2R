// iblis: std:c++17
struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
extern RTL_SRWLOCK* g_0000000141DDCEE8; // 0x0000000141DDCEE8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocHook_14076D540)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D540 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct WorldDesc_140766AD0;
struct Item   // a world
{
    char unk0x000[0x504];
    unsigned short nIndex;          // 0x504
    char unk0x506[0x840 - 0x506];
};
extern Item** g_00000001419966F8;   // 0x00000001419966F8

Item* sub_0000000140766C70(Item* pWorld, const WorldDesc_140766AD0* pDesc);   // 0x0000000140766C70

static inline void* AllocMemory_14076D540(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    return sub_0000000140BB4BD0()->Allocate(nSize, 16);
}

// Creates a world in the first free slot of the table; returns the slot, or 0xFFFF when all are taken.
// 0x0000000140766AD0
unsigned short sub_0000000140766AD0(const WorldDesc_140766AD0* pDesc)
{
    if (g_0000000141DDCEE8)
        AcquireSRWLockExclusive(g_0000000141DDCEE8);
    RTL_SRWLOCK* pLock = g_0000000141DDCEE8;
    unsigned short nResult = 0xFFFF;
    for (int i = 0; i < 0x800; ++i)
    {
        if (!g_00000001419966F8[i])
        {
            Item* pWorld = (Item*)AllocMemory_14076D540(sizeof(Item));
            sub_0000000140766C70(pWorld, pDesc);
            pLock = g_0000000141DDCEE8;
            g_00000001419966F8[i] = pWorld;
            nResult = (unsigned short)i;
            pWorld->nIndex = (unsigned short)i;
            break;
        }
    }
    if (pLock)
        ReleaseSRWLockExclusive(pLock);
    return nResult;
}
