// 0x0000000140406400  D2Game\src\Game\Game.cpp
// D2Game (Game.cpp line 2558): SrvProcessAllGames (named by its profiler site): once the server clock reaches the
// next frame time (0x142A9BFF4), locks every live game of the 1,024 slots (0x142A9C020; null and -1 are free/closing
// slots) through 0x1404062F0 and runs its server frame (0x140406550), then advances the frame time by 40 ms (25 Hz).
// Returns whether any game ran. Profiler scope as in 0x14073E560.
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

struct D2GameStrc;

extern unsigned int g_0000000142A9BFF4;   // 0x0000000142A9BFF4
extern D2GameStrc* g_0000000142A9C020[0x400];   // 0x0000000142A9C020

void* sub_00000001404062F0(D2GameStrc* pGame);   // 0x00000001404062F0
void sub_0000000140406550(void* pGame);   // 0x0000000140406550

int SrvProcessAllGames(unsigned int nTickMs);

// 0x0000000140406400
int SrvProcessAllGames(unsigned int nTickMs)
{
    static const ProfilerSite tSite = { "int __cdecl SrvProcessAllGames(unsigned long)", "SrvProcessAllGames", "D2Game\\src\\Game\\Game.cpp", 2558 };
    ProfilerScope tScope(&tSite);

    int bProcessed = 0;
    if (g_0000000142A9BFF4 <= nTickMs)
    {
        for (unsigned int i = 0; i < 0x400; ++i)
        {
            D2GameStrc* pSlot = g_0000000142A9C020[i];
            // null and -1 both rejected by one unsigned compare (the image tests slot + 1 > 1)
            if (reinterpret_cast<unsigned long long>(pSlot) + 1 > 1)
            {
                void* pGame = sub_00000001404062F0(pSlot);
                if (pGame)
                {
                    bProcessed = 1;
                    sub_0000000140406550(pGame);
                }
            }
        }

        g_0000000142A9BFF4 += 40;
    }

    return bProcessed;
}
