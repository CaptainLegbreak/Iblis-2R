#include <intrin.h>
#pragma intrinsic(_ReturnAddress)
// The verified helper of D2Assert.h, kept in the unit so that the compiler sees which registers it leaves alone.
// 0x000000014074FF70
static __declspec(noinline) const char* FOG_GetReturnAddress()
{
    return (const char*)_ReturnAddress();
}
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
extern "C" [[noreturn]] void __cdecl exit(int nCode);   // 0x00000001414E7F88
#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0); exit(-1); }

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct RosterPet_1400E4A40
{
    unsigned int dwUnitId;                  // 0x00
    RosterPet_1400E4A40* pNext;             // 0x08
};
struct List_140111680;
struct Unit_00000001400E7DA0
{
    char pad000[0x48];
    unsigned int nId;                       // 0x48
    char pad04C[0x24];
    List_140111680* pLinks;                  // 0x70
    RosterPet_1400E4A40* pNodes;            // 0x78
    char pad080[0x138 - 0x80];
    unsigned long long nOrder;              // 0x138
    char pad140[8];
    Unit_00000001400E7DA0* pNext;           // 0x148
};
struct D2RosterPendingStrc
{
    int nUnitId;                            // 0x00
    int nPending1;                          // 0x04
    int nPending2;                          // 0x08
};
static Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628
extern D2RosterPendingStrc gaRosterPending[8];   // 0x0000000141DE5630
struct Owner_1400D1160;
void sub_0000000140111680(List_140111680* pLinks);   // 0x0000000140111680
void sub_00000001400D1160(Owner_1400D1160* pOwner);   // 0x00000001400D1160
extern _RTL_SRWLOCK g_0000000141D22F08;   // 0x0000000141D22F08
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D22E70;   // 0x0000000141D22E70
void sub_0000000140B4DDE0(void* pLinks, char* pObject);   // 0x0000000140B4DDE0
struct Message
{
    unsigned long long pVtbl;               // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
void sub_00000001400D14A0();   // 0x00000001400D14A0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct UI
{
    void** table;                           // 0x00
};
struct IAllocator_0000000141527E90;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}
static __forceinline void SendRebuildList()
{
    auto target = HashName("PartyPanelMessage");
    auto action = HashName("RebuildList");
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.pVtbl = target;
    m.action = action;
    UI* const pUI = g_0000000141E076A8;
    if (pUI)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
        if (m.data)
        {
            using Free = void (*)(void*, void*);
            void*** const ppAllocator = reinterpret_cast<void***>(&reinterpret_cast<char&>(g_0000000141998D18));
            reinterpret_cast<Free>((*ppAllocator)[4])(ppAllocator, m.data);
        }
    }
}
static __forceinline int ROSTER_HasPet(const Unit_00000001400E7DA0* pEntry, unsigned int dwUnitId)
{
    for (RosterPet_1400E4A40* pPet = pEntry->pNodes; pPet; pPet = pPet->pNext)
    {
        if (pPet->dwUnitId == dwUnitId)
            return 1;
    }
    return 0;
}
static __forceinline Unit_00000001400E7DA0* ROSTER_Find(unsigned int dwUnitId)
{
    Unit_00000001400E7DA0* pEntry = g_0000000141DE5628;
    if (dwUnitId == -1)
        return nullptr;
    for (; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == dwUnitId || ROSTER_HasPet(pEntry, dwUnitId))
            return pEntry;
    }
    return nullptr;
}
static __forceinline Unit_00000001400E7DA0* ROSTER_Find2(unsigned int dwUnitId)
{
    for (Unit_00000001400E7DA0* pEntry = g_0000000141DE5628; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == dwUnitId || ROSTER_HasPet(pEntry, dwUnitId))
            return pEntry;
    }
    return nullptr;
}
inline unsigned long long GetOrder(unsigned int n) { Unit_00000001400E7DA0* const p = ROSTER_Find(n); return p ? p->nOrder : -1; }
inline unsigned long long GetOrder2(unsigned int n) { Unit_00000001400E7DA0* const p = ROSTER_Find2(n); return p ? p->nOrder : -1; }
inline void FreeEntry(Unit_00000001400E7DA0* pEntry)
{
    AcquireSRWLockExclusive(&g_0000000141D22F08);
    sub_0000000140B4DDE0(&g_0000000141D22E70, reinterpret_cast<char*>(pEntry));
    ReleaseSRWLockExclusive(&g_0000000141D22F08);
}

// Takes a player who leaves out of the roster and closes the gap in the order of the others.
// 0x00000001400D11E0
void sub_00000001400D11E0(unsigned int nUnitId)
{
    Unit_00000001400E7DA0* pEntry = g_0000000141DE5628;
    Unit_00000001400E7DA0* pPrevious = nullptr;
    D2_ASSERT(nUnitId != -1);
    unsigned long long nOrder = static_cast<unsigned long long>(-1);
    Unit_00000001400E7DA0* const pFound = ROSTER_Find(nUnitId);
    if (pFound)
        nOrder = pFound->nOrder;
    while (pEntry)
    {
        if (pEntry->nOrder > nOrder)
            --pEntry->nOrder;
        pEntry = pEntry->pNext;
    }
    pEntry = g_0000000141DE5628;
    while (pEntry)
    {
        if (pEntry->nId == nUnitId)
        {
            if (pPrevious)
                pPrevious->pNext = pEntry->pNext;
            else
                g_0000000141DE5628 = pEntry->pNext;
            sub_0000000140111680(pEntry->pLinks);
            pEntry->pLinks = nullptr;
            sub_00000001400D1160(reinterpret_cast<Owner_1400D1160*>(pEntry));
            FreeEntry(pEntry);
            pEntry = nullptr;
        }
        else
        {
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        }
    }
    for (int i = 0; i < 8; ++i)
    {
        if (gaRosterPending[i].nUnitId == nUnitId)
        {
            gaRosterPending[i].nUnitId = 0;
            gaRosterPending[i].nPending1 = 0;
            gaRosterPending[i].nPending2 = 0;
            break;
        }
    }
    sub_00000001400D14A0();
    SendRebuildList();
}
