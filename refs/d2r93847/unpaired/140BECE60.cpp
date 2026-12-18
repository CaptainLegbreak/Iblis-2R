// 0x0000000140BECE60  PopcornFX\source_tree\Runtime\pk_particles\src\Scripts\CPU\scripts_cpu_maths.cpp
// PopcornFX runtime: the CPU script function _FnMathsNoiseDerivative4, which hands its arguments to the kernel 0x140C645C0 (the
// second, a 16-byte slice, by value), as 0x140BEC680. PopcornFX profiler scope (a mutable site record with two extra
// fields), atomic as in 0x14073E560.
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)


struct ProfilerSite
{
    const char* szSignature;                         // +0x00
    const char* szFunction;                          // +0x08
    const char* szFile;                              // +0x10
    int nLine;                                       // +0x18
    unsigned short nUnk1C;                           // +0x1C
    unsigned short nUnk1E;                           // +0x1E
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

extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)

struct PopcornSlice
{
    void* pData;                                     // +0x00
    unsigned long long nCount;                       // +0x08

    // copy as a block (the image copies the 16 bytes with movups; a member-wise copy gives movaps)
    PopcornSlice(const PopcornSlice& tOther)
    {
        memcpy(this, &tOther, sizeof(*this));
    }
};

void sub_0000000140C645C0(void* pContext, PopcornSlice tArgs);   // 0x0000000140C645C0

namespace PopcornFX
{
namespace ParticleScript
{
namespace CPU
{
void _FnMathsNoiseDerivative4(void* pContext, const PopcornSlice& tArgs);
}
}
}

// 0x0000000140BECE60
void PopcornFX::ParticleScript::CPU::_FnMathsNoiseDerivative4(void* pContext, const PopcornSlice& tArgs)
{
    static ProfilerSite tSite = { "PopcornFX::ParticleScript::CPU::_FnMathsNoiseDerivative4::44", "PopcornFX::ParticleScript::CPU::_FnMathsNoiseDerivative4", "PopcornFX\\source_tree\\Runtime\\pk_particles\\src\\Scripts\\CPU\\scripts_cpu_maths.cpp", 1541, 0x33FF, 0xFF };
    ProfilerScope tScope(&tSite);

    sub_0000000140C645C0(pContext, tArgs);
}
