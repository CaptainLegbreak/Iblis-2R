extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern const char g_0000000141669E10[];   // 0x0000000141669E10
extern const char g_0000000141669648[];   // 0x0000000141669648
extern int g_0000000141CFAE90;   // 0x0000000141CFAE90

struct Mask_140796EF0
{
    const void* pBits;                      // 0x00
    unsigned int nBits;                     // 0x08
};
// A set of processors; a short one lies in the object itself.
struct Set_140796EF0
{
    int nState;                             // 0x00: the top bit says that the bits are elsewhere
    char aUnknown04[4];
    union { const void* pBits; char aBits[16]; };   // 0x08

    __forceinline const void* Bits() const
    {
        if (nState < 0)
            return pBits;
        return reinterpret_cast<const void*>((reinterpret_cast<unsigned long long>(aBits) + 3) & ~3ull);
    }
    __forceinline Mask_140796EF0 View() const { return Mask_140796EF0{ Bits(), nState & 0x7FFFFFFFu }; }
};
void sub_000000014077EE20(Set_140796EF0* pThis, const Mask_140796EF0* pMask);   // 0x000000014077EE20
struct Settings_140796EF0
{
    int nPriority;                          // 0x00
    unsigned int nMask;                     // 0x04
    Set_140796EF0 tProcessors;                      // 0x08
};
struct Manager_140796EF0
{
    char aUnknown00[0x20];
    Settings_140796EF0 tDefaults;                   // 0x20
};
extern Manager_140796EF0* g_0000000141CFAEB0;   // 0x0000000141CFAEB0
struct Buffers_140796DB0;
void sub_0000000140796DB0(Buffers_140796DB0* pThis, void* p, unsigned int n);   // 0x0000000140796DB0

struct Base_140796EF0
{
    const void* pVtbl;                      // 0x00
    int nState;                             // 0x08
    int n0C;                                // 0x0C
    int nIndex;                             // 0x10
    int nKind;                              // 0x14
    int nPriority;                          // 0x18
    unsigned int nMask;                     // 0x1C
    Set_140796EF0 tProcessors;                      // 0x20
    int n38;                                // 0x38
    unsigned int nThread;                   // 0x3C
    void* hThread;                          // 0x40
    int n48;                                // 0x48
    bool b4C;                               // 0x4C

    __forceinline void Apply(const Settings_140796EF0& t)
    {
        nPriority = t.nPriority;
        nMask = t.nMask;
        if (&t.tProcessors != &tProcessors)
        {
            const Mask_140796EF0 tMask = t.tProcessors.View();
            sub_000000014077EE20(&tProcessors, &tMask);
        }
    }
    __forceinline Base_140796EF0(int nTheKind, const Settings_140796EF0* pSettings)
        : pVtbl(g_0000000141669648), nState(0), n0C(0), nIndex(-1), nKind(nTheKind), nPriority(0), nMask(0xFFFF)
    {
        tProcessors.nState = 0;
        n38 = 0;
        nThread = GetCurrentThreadId();
        n48 = g_0000000141CFAE90;
        hThread = nullptr;
        b4C = false;
        if (pSettings)
            Apply(*pSettings);
        else
            Apply(g_0000000141CFAEB0->tDefaults);
    }
};
struct Worker_140796EF0 : Base_140796EF0
{
    int n50;                                // 0x50
    char aUnknown54[4];
    char tBuffers[0x20];                    // 0x58

    Worker_140796EF0(void* p, unsigned int n, int nKind, const Settings_140796EF0* pSettings);
};

// 0x0000000140796EF0
Worker_140796EF0::Worker_140796EF0(void* p, unsigned int n, int nKind, const Settings_140796EF0* pSettings)
    : Base_140796EF0(nKind, pSettings)
{
    pVtbl = g_0000000141669E10;
    n50 = 0;
    sub_0000000140796DB0(reinterpret_cast<Buffers_140796DB0*>(tBuffers), p, n);
}
