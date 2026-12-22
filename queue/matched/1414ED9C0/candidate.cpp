extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct RefCount_1414ED9C0
{
    void* pVtbl;            // 0x00
    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Platform_1414ED9C0;

// A shared pointer made from a weak one: null when the object is already gone.
struct Handle_1414ED9C0
{
    Platform_1414ED9C0* p;
    RefCount_1414ED9C0* pRefCount;
};

struct Options_1414ED9C0
{
    char pad000[0x1E8];
    Platform_1414ED9C0* pPlatform;          // 0x1E8  (weak)
    RefCount_1414ED9C0* pPlatformRef;       // 0x1F0
};

struct Telemetry_1414ED9C0
{
    char pad00[0x18];
    Options_1414ED9C0* m_options;           // 0x18

    Handle_1414ED9C0 GetPlatform();
};

// Returns the telemetry platform (locked from the options' weak pointer), logging when none has been set up.
// 0x00000001414ED9C0
Handle_1414ED9C0 Telemetry_1414ED9C0::GetPlatform()
{
    if (!m_options->pPlatform && sub_00000001414DDBA0() && sub_00000001414DDBA0() <= 4)
        sub_0000000140BD1C10("Telemetry", 4, "<>", 0, "m_options->platform is NULL!");
    Handle_1414ED9C0 tResult;
    tResult.p = m_options->pPlatform;
    tResult.pRefCount = m_options->pPlatformRef;
    if (tResult.pRefCount && !tResult.pRefCount->IncrefNz())
        tResult.p = nullptr;
    return tResult;
}
