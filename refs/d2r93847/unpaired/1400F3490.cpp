// 0x00000001400F3490  Source/D2Client/Game/View.cpp
// ViewDraw2. Adapted from Iblis-Codex's ViewDraw2 (1.14d 0x00476BC0, Source/D2Client/GAME/View.cpp); the profiler
// scope is the one of verified 0x14018DB60. D2R drops the scale-factor updates and the debug light pass, gives the
// room colour update the player's data set and shows the summit backdrop on two levels.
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
struct D2ActiveRoomStrc;

struct D2CellFileStrc;

struct D2ViewStrc
{
    char _unk0x00[0x0C];
    int nRight;                                      // +0x0C
    int nBottom;                                     // +0x10
    char _unk0x14[0x34];
    unsigned int dwFlags;                            // +0x48
};

int sub_000000014008B2D0();   // 0x000000014008B2D0
int sub_000000014008B300();   // 0x000000014008B300
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_00000001400E2EA0();   // 0x00000001400E2EA0
void VIEW_DrawSummitBackdrop(D2UnitStrc* pPlayer);   // 0x00000001400F40D0
void sub_00000001400F4B00();   // 0x00000001400F4B00
void sub_00000001400F5E00();   // 0x00000001400F5E00
void sub_00000001400F60C0();   // 0x00000001400F60C0
void sub_00000001401CCCD0();   // 0x00000001401CCCD0
void sub_000000014021D3E0(D2ViewStrc* pView);   // 0x000000014021D3E0
void sub_000000014021D4F0(D2ViewStrc* pView);   // 0x000000014021D4F0
void sub_000000014021DEE0(unsigned char nDataSet);   // 0x000000014021DEE0
void sub_000000014021E0A0(D2ViewStrc* pView);   // 0x000000014021E0A0
void sub_000000014021E350(D2ViewStrc* pView);   // 0x000000014021E350
void sub_000000014021E5D0(D2ViewStrc* pView);   // 0x000000014021E5D0
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void sub_0000000140334E80(int* pX, int* pY);   // 0x0000000140334E80
int UNITS_GetPrecisionX(const D2UnitStrc* pUnit);   // 0x0000000140349D90
int UNITS_GetPrecisionY(const D2UnitStrc* pUnit);   // 0x0000000140349DE0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_00000001406BBE30(int nX, int nY);   // 0x00000001406BBE30
int sub_0000000140901D90();   // 0x0000000140901D90
void sub_000000014145F260(D2CellFileStrc* pCellFile);   // 0x000000014145F260

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0
extern unsigned int gdwLightTick;   // 0x0000000142A44800
extern int gnViewEffectMagnitude;   // 0x0000000142A44814
extern int gnViewShiftX;   // 0x0000000142A44818
extern int gnViewShiftY;   // 0x0000000142A4481C
extern D2CellFileStrc* gpSummitCel;   // 0x0000000142A44820
extern D2CellFileStrc* gpCloudCel;   // 0x0000000142A44828

// 0x00000001400F3490
void sub_00000001400F3490(D2ViewStrc* pView)
{
    static const ProfilerSite tSite = { "void __cdecl ViewDraw2(struct TVIEWDATA *)", "ViewDraw2", "D2Client\\src\\Game\\View.cpp", 720 };
    ProfilerScope tScope(&tSite);

    if (!pView->nRight && !pView->nBottom)
    {
        return;
    }

    if (sub_0000000140901D90())
    {
        D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
        int nX = UNITS_GetPrecisionX(pPlayer);
        int nY = UNITS_GetPrecisionY(pPlayer);
        int nOffsetX = 0;
        int nOffsetY = 0;
        if (gnViewEffectMagnitude)
        {
            nOffsetX = gnViewShiftX << 16;
            nOffsetY = gnViewShiftY << 16;
            sub_0000000140334E80(&nOffsetX, &nOffsetY);
            nX += nOffsetX;
            nY += nOffsetY;
        }
        sub_00000001406BBE30(nX, nY);
    }

    const unsigned int nTick = sub_000000014008B300();
    if (nTick > gdwLightTick)
    {
        gdwLightTick = nTick;
        sub_00000001400E2EA0();
    }

    D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
    sub_000000014021DEE0(UNITS_GetDataSet(pPlayer));
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (DUNGEON_GetLevelIdFromRoom(pRoom) == 74)
    {
        sub_00000001400F4B00();
    }
    if (DUNGEON_GetLevelIdFromRoom(pRoom) == 120 || DUNGEON_GetLevelIdFromRoom(pRoom) == 137)
    {
        VIEW_DrawSummitBackdrop(pPlayer);
    }
    else
    {
        if (gpSummitCel)
        {
            sub_000000014145F260(gpSummitCel);
            gpSummitCel = 0;
        }
        if (gpCloudCel)
        {
            sub_000000014145F260(gpCloudCel);
            gpCloudCel = 0;
        }
    }

    if (pView->dwFlags & gdwBitMasks[0])
    {
        sub_000000014021E0A0(pView);
    }
    sub_000000014021D3E0(pView);
    sub_00000001400F60C0();
    if (pView->dwFlags & gdwBitMasks[3])
    {
        sub_000000014021E350(pView);
    }
    sub_000000014021E5D0(pView);
    if (pView->dwFlags & gdwBitMasks[1])
    {
        sub_000000014021D4F0(pView);
    }
    sub_00000001400F5E00();
    sub_00000001401CCCD0();
}
