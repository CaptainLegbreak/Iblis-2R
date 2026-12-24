// iblis: std:c++17
struct RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK*);
extern RTL_SRWLOCK* g_0000000141CEDCD8; // 0x0000000141CEDCD8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

struct WorldDesc_1406F6DD0;
struct Item   // a world
{
    char unk0x000[0x504];
    unsigned short nIndex;          // 0x504
    char unk0x506[0x840 - 0x506];
};
extern Item** g_00000001418A7498;   // 0x00000001418A7498

Item* sub_00000001406F6F70(Item* pWorld, const WorldDesc_1406F6DD0* pDesc);   // 0x00000001406F6F70

static inline void* AllocMemory_1406FD840(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    return sub_0000000140B3AC60()->Allocate(nSize, 16);
}

// Creates a world in the first free slot of the table; returns the slot, or 0xFFFF when all are taken.
// 0x00000001406F6DD0
unsigned short sub_00000001406F6DD0(const WorldDesc_1406F6DD0* pDesc)
{
    if (g_0000000141CEDCD8)
        AcquireSRWLockExclusive(g_0000000141CEDCD8);
    RTL_SRWLOCK* pLock = g_0000000141CEDCD8;
    unsigned short nResult = 0xFFFF;
    for (int i = 0; i < 0x800; ++i)
    {
        if (!g_00000001418A7498[i])
        {
            Item* pWorld = (Item*)AllocMemory_1406FD840(sizeof(Item));
            sub_00000001406F6F70(pWorld, pDesc);
            pLock = g_0000000141CEDCD8;
            g_00000001418A7498[i] = pWorld;
            nResult = (unsigned short)i;
            pWorld->nIndex = (unsigned short)i;
            break;
        }
    }
    if (pLock)
        ReleaseSRWLockExclusive(pLock);
    return nResult;
}
