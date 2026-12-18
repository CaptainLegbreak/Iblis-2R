// 0x000000014082F870  D2Sound\src\D2SoundUtil.cpp
// D2R-only (D2Sound): D2Sound::FilesystemCallbacks::SeekSoundFileStream (named by its profiler site,
// D2SoundUtil.cpp line 208): asserts the stream's archive file handle (BC_ASSERT with a message, line 210), seeks it
// through 0x140A010E0 and reports whether it reached the position. Profiler scope as in 0x14073E560.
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

struct sub_0000000140A010E0_Object
{
    unsigned long long Run(unsigned long long nPosition);   // 0x0000000140A010E0
    // iblis: differs the verified Run() is written void(); its body passes rdx through to the eighth virtual (a seek) and returns the sixth's result (the position), which this caller compares
};

struct SoundFileStream
{
    sub_0000000140A010E0_Object* pFile;              // +0x00
};

namespace D2Sound
{
struct FilesystemCallbacks
{
    static bool SeekSoundFileStream(SoundFileStream* pStream, unsigned int nPosition);
};
}

// 0x000000014082F870
bool D2Sound::FilesystemCallbacks::SeekSoundFileStream(SoundFileStream* pStream, unsigned int nPosition)
{
    static const ProfilerSite tSite = { "D2Sound::SeekSoundFileStream", "D2Sound::FilesystemCallbacks::SeekSoundFileStream", "D2Sound\\src\\D2SoundUtil.cpp", 208, 0x0, 0xEE };
    ProfilerScope tScope(&tSite);

    if (pStream->pFile == nullptr)
    {
        if ([](...) -> bool
        {
#line 210 "D2Sound\\src\\D2SoundUtil.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Invalid file handle!\"", "Assertion Failed", "BC_ASSERT: fileHandle != nullptr" };
            return D2_ReportAssertMessage(&site, "Invalid file handle!");
        }())
            __debugbreak();
    }

    return pStream->pFile->Run(nPosition) == nPosition;
}
