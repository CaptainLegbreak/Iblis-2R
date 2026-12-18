// 0x000000014018E390  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): TargetingController::GetUnitTargetType (the profiler site names it, line 1140):
// classifies pTarget relative to the player for the targeting score: special monsters first (6, 5), then pets and
// players owned by or allied with the player (7, 8, 9, 10), otherwise by unit type (player 0, monster 1, object 2,
// item 3, tile 4), -1 for anything else. Profiler scope as in 0x14073E560 (std::atomic flag and frame).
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
    int dwUnitType;                                  // +0x00
};

struct TargetingController;

int sub_000000014009ABA0(D2UnitStrc* pUnit);   // 0x000000014009ABA0
int sub_000000014034F5A0(D2UnitStrc* pUnit);   // 0x000000014034F5A0
int UNITS_GetUnitFlag02(const D2UnitStrc* pUnit);   // 0x00000001403500E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
int sub_000000014013ABA0_GetPetOwnerId(int nUnitId);   // 0x000000014013ABA0
int sub_000000014013AB80_GetPetType(int nUnitId);   // 0x000000014013AB80
int sub_0000000140136A70(int nUnitId, int nOtherId);   // 0x0000000140136A70
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
int sub_00000001400971E0(D2UnitStrc* pPlayer, D2UnitStrc* pUnit, int nUnk);   // 0x00000001400971E0

// 0x000000014018E390
int sub_000000014018E390_GetUnitTargetType(TargetingController* pController, D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    static const ProfilerSite tSite = { "enum TargetingController::UNIT_TARGET_TYPE __cdecl TargetingController::GetUnitTargetType(struct UNIT *,struct UNIT *)", "TargetingController::GetUnitTargetType", "D2Client\\src\\Game\\TargetingController.cpp", 1140 };
    ProfilerScope tScope(&tSite);

    if (pTarget->dwUnitType == 1)
    {
        if (sub_000000014009ABA0(pTarget))
        {
            return 6;
        }

        if (!sub_000000014034F5A0(pTarget) && UNITS_GetUnitFlag02(pTarget))
        {
            return 5;
        }
    }

    if (pTarget->dwUnitType == 0 || pTarget->dwUnitType == 1)
    {
        unsigned int nOwnerId = UNITS_GetUnitId(pTarget, "D2Client\\src\\Game\\TargetingController.cpp", 1156);
        if (pTarget->dwUnitType == 1)
        {
            nOwnerId = sub_000000014013ABA0_GetPetOwnerId(nOwnerId);
        }
        else if (sub_000000014009ABA0(pTarget))
        {
            return 9;
        }

        if (nOwnerId == UNITS_GetUnitId(pPlayer, "D2Client\\src\\Game\\TargetingController.cpp", 1166))
        {
            if (sub_000000014013AB80_GetPetType(UNITS_GetUnitId(pTarget, "D2Client\\src\\Game\\TargetingController.cpp", 1168)) == 7)
            {
                return 8;
            }

            return 7;
        }

        if (nOwnerId != -1)
        {
            if (sub_0000000140136A70(UNITS_GetUnitId(pPlayer, "D2Client\\src\\Game\\TargetingController.cpp", 1182), nOwnerId))
            {
                return 8;
            }

            if (sub_000000014034F5A0(pTarget) && sub_00000001400971E0(sub_000000014009A480(sub_000000014008B2D0()), pTarget, -1))
            {
                return 10;
            }
        }
    }

    switch (pTarget->dwUnitType)
    {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    }

    return -1;
}
