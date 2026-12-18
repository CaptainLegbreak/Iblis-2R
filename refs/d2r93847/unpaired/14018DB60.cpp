// 0x000000014018DB60  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): TargetingController::GetLootTarget (the profiler site names it, line 437): inside a
// profiler scope, the first of the 16 slots 0x140117D20 reads that holds 0x166 or 0x172 picks the target, found by
// 0x14018DDE0 for that id; null when none does.
// The scope: when the profiler context (0x1412A5A20) is on (+0x118), a begin event (type 0xD, the tick count and the
// site record) goes into the thread's event buffer (0x1412A5D30), and on leaving, if the context's frame (+0x120) is
// unchanged, an end event (type 0xF). The buffer holds 0x80 events of 0x20 bytes at +0x48 and its count at +0x28;
// 0x140078490 flushes it each time the count reaches a multiple of 0x80.
// The site record's strings are written as literals: the tree names the class's unit type D2UnitStrc, so __FUNCSIG__
// would not give the original's "struct UNIT *__cdecl TargetingController::GetLootTarget(void)".
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)

struct D2UnitStrc;
struct TargetingController;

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

struct ProfilerContext
{
    char _unk0x000[0x118];
    volatile bool bEnabled;                          // +0x118
    char _unk0x119[0x7];
    volatile unsigned long long nFrame;              // +0x120
};

void sub_0000000140078490(ProfilerBuffer* pBuffer, unsigned long long nCount);   // 0x0000000140078490
int sub_0000000140117D20(int nSlot);   // 0x0000000140117D20
D2UnitStrc* sub_000000014018DDE0(TargetingController* pController, int nId);   // 0x000000014018DDE0
ProfilerContext* sub_00000001412A5A20();   // 0x00000001412A5A20
ProfilerBuffer* sub_00000001412A5D30();   // 0x00000001412A5D30

struct ProfilerScope
{
    bool bActive;
    unsigned long long nFrame;

    ProfilerScope(const ProfilerSite* pSite)
    {
        if (sub_00000001412A5A20()->bEnabled)
        {
            bActive = true;
            nFrame = sub_00000001412A5A20()->nFrame;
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
        if (bActive && sub_00000001412A5A20()->nFrame == nFrame)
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

// 0x000000014018DB60
D2UnitStrc* sub_000000014018DB60_GetLootTarget(TargetingController* pController)
{
    static const ProfilerSite tSite = { "struct UNIT *__cdecl TargetingController::GetLootTarget(void)", "TargetingController::GetLootTarget", "D2Client\\src\\Game\\TargetingController.cpp", 437 };
    ProfilerScope tScope(&tSite);

    for (int nSlot = 0; nSlot < 16; ++nSlot)
    {
        const int nId = sub_0000000140117D20(nSlot);
        if (nId == 0x166)
        {
            return sub_000000014018DDE0(pController, 0x166);
        }

        if (nId == 0x172)
        {
            return sub_000000014018DDE0(pController, 0x172);
        }
    }

    return nullptr;
}
