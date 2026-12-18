// 0x000000014082E440  D2Sound\src\D2SoundUtil.cpp
// D2R-only (D2Sound): D2Sound::FilesystemCallbacks::CloseSoundFileStream (named by its profiler site,
// D2SoundUtil.cpp line 175): asserts the stream's archive file handle
// (BC_ASSERT with a message, line 177) and closes it through 0x1409FFE50; always succeeds.
// Profiler scope as in 0x14073E560.
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)


struct ProfilerSite
{
    const char* szSignature;                         // +0x00
    const char* szFunction;                          // +0x08
    const char* szFile;                              // +0x10
    int nLine;                                       // +0x18
    unsigned short nUnk1C;                           // +0x1C
    unsigned char nUnk1E;                            // +0x1E (0xEE at the D2Sound file-callback sites)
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

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs the message assert's site carries the BC_ASSERT details (five fields), as at 0x14048EA70

struct D2ArchiveFileStrc;

struct SoundFileStream
{
    D2ArchiveFileStrc* pFile;                        // +0x00
};

void sub_00000001409FFE50(D2ArchiveFileStrc* pFile);   // 0x00000001409FFE50

namespace D2Sound
{
struct FilesystemCallbacks
{
    static bool CloseSoundFileStream(SoundFileStream* pStream);
};
}

// 0x000000014082E440
bool D2Sound::FilesystemCallbacks::CloseSoundFileStream(SoundFileStream* pStream)
{
    static const ProfilerSite tSite = { "D2Sound::CloseSoundFileStream", "D2Sound::FilesystemCallbacks::CloseSoundFileStream", "D2Sound\\src\\D2SoundUtil.cpp", 175, 0, 0xEE };
    ProfilerScope tScope(&tSite);

    if (pStream->pFile == nullptr)
    {
        if ([](...) -> bool
        {
#line 177 "D2Sound\\src\\D2SoundUtil.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Attempting to close a handle that is already closed!\"", "Assertion Failed", "BC_ASSERT: fileHandle != nullptr" };
            return D2_ReportAssertMessage(&site, "Attempting to close a handle that is already closed!");
        }())
            __debugbreak();
    }
    sub_00000001409FFE50(pStream->pFile);
    return true;
}
