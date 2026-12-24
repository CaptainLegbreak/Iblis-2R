extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
int sub_000000014144F570();   // 0x000000014144F570

struct RefCount_14145F390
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

struct Platform_14145F390;

// A shared pointer made from a weak one: null when the object is already gone.
struct Handle_14145F390
{
    Platform_14145F390* p;
    RefCount_14145F390* pRefCount;
};

struct Options_14145F390
{
    char pad000[0x1E8];
    Platform_14145F390* pPlatform;          // 0x1E8  (weak)
    RefCount_14145F390* pPlatformRef;       // 0x1F0
};

struct Telemetry_14145F390
{
    char pad00[0x18];
    Options_14145F390* m_options;           // 0x18

    Handle_14145F390 GetPlatform();
};

// Returns the telemetry platform (locked from the options' weak pointer), logging when none has been set up.
// 0x000000014145F390
Handle_14145F390 Telemetry_14145F390::GetPlatform()
{
    if (!m_options->pPlatform && sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, "m_options->platform is NULL!");
    Handle_14145F390 tResult;
    tResult.p = m_options->pPlatform;
    tResult.pRefCount = m_options->pPlatformRef;
    if (tResult.pRefCount && !tResult.pRefCount->IncrefNz())
        tResult.p = nullptr;
    return tResult;
}
