// 0x000000014018D960  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): TargetingController::GetInteractionTarget (profiler site, line 352).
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

struct D2UnitStrc;
struct TargetingController;

struct D2ObjectsTxt
{
    char _unk0x00[0xFA];
    unsigned char nIsDoor;                           // +0xFA
    char _unk0xFB[0x2C];
    unsigned char nSubClass;                         // +0x127
};

int sub_0000000140117D20(int nSlot);   // 0x0000000140117D20
D2UnitStrc* sub_000000014018DDE0(TargetingController* pController, int nId);   // 0x000000014018DDE0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int sub_000000014018E390(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014018E390
// iblis: differs the third argument is the target unit (UNITS_GetUnitClassId and the Objects.txt record are read from it here); 0x14018D370 calls it TargetingEntry*
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
int sub_0000000140348650(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nRangeBonus, int nArg);   // 0x0000000140348650
int sub_00000001403B7490(D2UnitStrc* pUnit);   // 0x00000001403B7490

extern bool g_00000001422BD840;   // 0x00000001422BD840

// 0x000000014018D960
D2UnitStrc* sub_000000014018D960_GetInteractionTarget(TargetingController* pController, unsigned int nPlayerId)
{
    static const ProfilerSite tSite = { "struct UNIT *__cdecl TargetingController::GetInteractionTarget(unsigned int)", "TargetingController::GetInteractionTarget", "D2Client\\src\\Game\\TargetingController.cpp", 352 };
    ProfilerScope tScope(&tSite);

    D2UnitStrc* pPlayer = sub_000000014009A480(nPlayerId);
    D2UnitStrc* pTarget = sub_000000014018DDE0(pController, 0x165);
    const int nMode = sub_0000000140117D20(0);
    if (g_00000001422BD840 && nMode != 0x165)
    {
        bool bKeep = false;
        if (pTarget)
        {
            const int nRelation = sub_000000014018E390(pController, pPlayer, pTarget);
            if (nRelation == 9)
            {
                bKeep = true;
            }
            else if (nRelation == 2)
            {
                const int nClassId = UNITS_GetUnitClassId(pTarget, "D2Client\\src\\Game\\TargetingController.cpp", 375);
                const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(UNITS_GetDataSet(pTarget), nClassId);
                if ((pObjectsTxtRecord->nSubClass & 0x25) || pObjectsTxtRecord->nIsDoor)
                {
                    bKeep = true;
                }
            }
            else if (nRelation == 4)
            {
                bKeep = true;
            }
        }

        D2UnitStrc* pOther = sub_000000014018DDE0(pController, nMode);
        if (!bKeep && pOther && (sub_0000000140348650(pPlayer, pOther, 0, 0) || sub_00000001403B7490(pPlayer)))
        {
            pTarget = nullptr;
        }
    }

    return pTarget;
}
