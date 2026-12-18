// 0x0000000140192D40  Source/D2Client/Game/AutoGoldManager.cpp
// D2R-only (auto gold pickup): AutoGoldManager::UnitTestSelect (profiler site, line 27): for a gold pile on the
// ground or dropping that the player can pick up (0x1407A2CA0) while auto gold is on (setting 0x1400E02B0), keeps
// the manager's list of piles current: a known pile gets its new targeting distance (0x14018B350, slot 8) or is
// erased when it has none (-1); a new one with a distance is appended {id, distance, time, dropping}. Returns false
// only when 0x14008AFA0 is 1 and the unit is not selectable (flag 0x400 with no owner type).
// Profiler scope as in 0x14073E560 (std::atomic flag and frame).
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)


struct ProfilerSite
{
    const char* szSignature;                         // +0x00
    const char* szFunction;                          // +0x08
    const char* szFile;                              // +0x10
    int nLine;                                       // +0x18
};

#pragma pack(push, 1)
struct ProfilerEvent
{
    unsigned char nType;                             // +0x00
    unsigned long long nTicks;                       // +0x01
    const ProfilerSite* pSite;                       // +0x09
    char _unk0x11[0xF];
};
#pragma pack(pop)

struct ProfilerBuffer
{
    char _unk0x00[0x28];
    unsigned long long nCount;                       // +0x28
    char _unk0x30[0x18];
    ProfilerEvent* pEvents;                          // +0x48
};

extern "C" char __iso_volatile_load8(const volatile char*);
extern "C" __int64 __iso_volatile_load64(const volatile __int64*);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(__iso_volatile_load8)
#pragma intrinsic(__iso_volatile_load64)
#pragma intrinsic(_ReadWriteBarrier)

struct AtomicBool
{
    bool bValue;

    bool load() const
    {
        char nByte = __iso_volatile_load8(reinterpret_cast<const volatile char*>(&bValue));
        _ReadWriteBarrier();
        return reinterpret_cast<bool&>(nByte);
    }
};

struct AtomicU64
{
    unsigned long long nValue;

    unsigned long long load() const
    {
        unsigned long long nResult = __iso_volatile_load64(reinterpret_cast<const volatile __int64*>(&nValue));
        _ReadWriteBarrier();
        return nResult;
    }
};

struct ProfilerContext
{
    char _unk0x000[0x118];
    AtomicBool bEnabled;                             // +0x118
    char _unk0x119[0x7];
    AtomicU64 nFrame;                                // +0x120
};

void sub_0000000140078490(ProfilerBuffer* pBuffer, unsigned long long nCount);   // 0x0000000140078490
ProfilerContext* sub_00000001412A5A20();   // 0x00000001412A5A20
ProfilerBuffer* sub_00000001412A5D30();   // 0x00000001412A5D30

struct ProfilerScope
{
    bool bActive;
    unsigned long long nFrame;

    ProfilerScope(const ProfilerSite* pSite)
    {
        if (sub_00000001412A5A20()->bEnabled.load())
        {
            bActive = true;
            nFrame = sub_00000001412A5A20()->nFrame.load();
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xD;
            pEvent->nTicks = __rdtsc();
            pEvent->pSite = pSite;
            pBuffer->nCount = nCount + 1;
        }
        else
        {
            bActive = false;
        }
    }

    ~ProfilerScope()
    {
        if (bActive && sub_00000001412A5A20()->nFrame.load() == nFrame)
        {
            ProfilerBuffer* pBuffer = sub_00000001412A5D30();
            const unsigned long long nCount = pBuffer->nCount;
            const unsigned long long nIndex = nCount & 0x7F;
            if (!nIndex)
            {
                sub_0000000140078490(pBuffer, nCount);
            }

            ProfilerEvent* pEvent = &pBuffer->pEvents[nIndex];
            pEvent->nType = 0xF;
            pEvent->nTicks = __rdtsc();
            pBuffer->nCount = nCount + 1;
        }
    }
};

struct D2UnitStrc
{
    char _unk0x00[0xE8];
    int dwOwnerType;                                 // +0xE8
};

struct D2SettingStrc;
struct ControllerManager;
struct TargetingController;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);   // +0x08
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct D2GoldEntry
{
    int nUnitId;                                     // +0x00
    float fDistance;                                 // +0x04
    int nTime;                                       // +0x08
    bool bDropping;                                  // +0x0C
};

struct D2GoldListNodeBase
{
    D2GoldListNodeBase* pPrev;                       // +0x00
    D2GoldListNodeBase* pNext;                       // +0x08
};

struct D2GoldListNode : D2GoldListNodeBase
{
    D2GoldEntry tEntry;                              // +0x10
};

struct D2GoldListIterator
{
    D2GoldListNodeBase* p;
};

struct D2GoldList
{
    D2GoldListNodeBase m_end;                        // +0x00
    unsigned long long m_size;                       // +0x10

    D2GoldListIterator erase(D2GoldListIterator it);   // 0x00000001401933D0
};

struct D2PickupContextStrc
{
    char _unk0x00[0x30];
    void* pPickup;                                   // +0x30
};

struct AutoGoldManager
{
    D2GoldList tPiles;                               // +0x00

    bool UnitTestSelect(D2UnitStrc* pPlayer, D2UnitStrc* pUnit);
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int ITEMS_GetPrimaryType(D2UnitStrc* pUnit);   // 0x0000000140372C90
D2PickupContextStrc* sub_0000000140685750();   // 0x0000000140685750
bool sub_00000001407A2CA0(void* pPickup, D2UnitStrc* pUnit);   // 0x00000001407A2CA0
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
float sub_000000014018B350(ControllerManager* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget, int nClassId);   // 0x000000014018B350
// iblis: differs called with 0x140144640's result (the controller manager), not a TargetingController
D2SettingStrc* sub_00000001400E02B0();   // 0x00000001400E02B0
int sub_0000000140D2E490(D2SettingStrc* pSetting);   // 0x0000000140D2E490
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int sub_000000014008B300();   // 0x000000014008B300
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
int sub_000000014034FB00_TestFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00
int sub_000000014008AFA0();   // 0x000000014008AFA0

// 0x0000000140192D40
bool AutoGoldManager::UnitTestSelect(D2UnitStrc* pPlayer, D2UnitStrc* pUnit)
{
    static const ProfilerSite tSite = { "bool __cdecl AutoGoldManager::UnitTestSelect(struct UNIT *,struct UNIT *)", "AutoGoldManager::UnitTestSelect", "D2Client\\src\\Game\\AutoGoldManager.cpp", 27 };
    ProfilerScope tScope(&tSite);

    if (UNITS_GetUnitType(pUnit) != 4 || ITEMS_GetPrimaryType(pUnit) != 4 || !sub_00000001407A2CA0(sub_0000000140685750()->pPickup, pUnit))
    {
        return true;
    }

    ControllerManager* pManager = sub_0000000140144640();
    const float fDistance = sub_000000014018B350(pManager, pPlayer, pUnit, 8);
    if (!sub_0000000140D2E490(sub_00000001400E02B0()))
    {
        return true;
    }

    if (UNITS_GetUnitMode(pUnit) == 5 || UNITS_GetUnitMode(pUnit) == 3)
    {
        D2GoldListNodeBase* pNode = tPiles.m_end.pNext;
        for (; pNode != &tPiles.m_end; pNode = pNode->pNext)
        {
            if (sub_000000014009A5D0_FindUnit(static_cast<D2GoldListNode*>(pNode)->tEntry.nUnitId, 4) == pUnit)
            {
                break;
            }
        }

        if (pNode != &tPiles.m_end)
        {
            if (fDistance == -1.0f)
            {
                D2GoldListIterator it = { pNode };
                tPiles.erase(it);
            }
            else
            {
                static_cast<D2GoldListNode*>(pNode)->tEntry.fDistance = fDistance;
            }
        }
        else if (fDistance != -1.0f)
        {
            D2GoldEntry tEntry;
            tEntry.bDropping = false;
#line 75 "D2Client\\src\\Game\\AutoGoldManager.cpp"
            tEntry.nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
            tEntry.fDistance = fDistance;
            tEntry.nTime = sub_000000014008B300();
            if (UNITS_GetUnitMode(pUnit) == 5)
            {
                tEntry.bDropping = true;
            }

            DamageAllocator* pAllocator = FOG_GetAllocator();
            auto pfAlloc = pAllocator->pVTable->pfAlloc;
            D2GoldListNode* pNew = static_cast<D2GoldListNode*>(pfAlloc(pAllocator, sizeof(D2GoldListNode), 16));
            pNew->tEntry = tEntry;
            pNew->pPrev = tPiles.m_end.pPrev;
            pNew->pNext = &tPiles.m_end;
            tPiles.m_end.pPrev = pNew;
            pNew->pPrev->pNext = pNew;
            ++tPiles.m_size;
        }
    }

    const bool bSelectable = sub_000000014034FB00_TestFlag(pUnit, 0x400) && !pUnit->dwOwnerType;
    return sub_000000014008AFA0() != 1 || bSelectable;
}
