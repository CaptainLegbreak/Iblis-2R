extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// A slot number; the shared invalid one means there is none.
struct Index_140E223E0
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct ThreadSlot_140E59EF0
{
    unsigned long nThreadId;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern bool g_0000000141CF8314;   // 0x0000000141CF8314
extern ThreadSlot_140E59EF0* g_0000000141D3AFD0;   // 0x0000000141D3AFD0

// Which of the threads that registered this one is.
inline Index_140E223E0 GetThreadSlot()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141CF8314 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141D3AFD0[i].nThreadId == nThreadId)
                return Index_140E223E0{ i };
            ++i;
        } while (i < 0x80);
    }
    return *(Index_140E223E0*)&g_0000000141C48F60;
}

// The working memory that each thread has for the runner.
struct ThreadMemory_140E223E0
{
    void* p00;                              // 0x00
    unsigned int n08;                       // 0x08
    bool bInUse;                            // 0x0C
};
extern ThreadMemory_140E223E0* g_0000000141D1F6C0;   // 0x0000000141D1F6C0

struct Inputs_140E223E0
{
    void* pData;                            // 0x00
    int nCount;                             // 0x08
};
struct Zeros_140E223E0
{
    void* a[5];                             // 0x00
};
// What a run of the code works with.
struct State_140E223E0
{
    void* pMemory;                          // 0x00
    Zeros_140E223E0 t08;                   // 0x08
    int n30;                                // 0x30
    unsigned int nAt;                             // 0x34

    State_140E223E0() : pMemory(nullptr), n30(0), nAt(0) { memset(&t08, 0, sizeof(t08)); }
    void Release()
    {
        if (pMemory)
            g_0000000141D1F6C0[GetThreadSlot().nValue].bInUse = false;
    }
};
bool sub_0000000140E53820(State_140E223E0* pState, unsigned int nCount, void* pLayout, const Inputs_140E223E0& tInputs);   // 0x0000000140E53820

struct Program_140E223E0;
struct Run_140E223E0
{
    Program_140E223E0* pProgram;            // 0x00
    void* pTarget;                          // 0x08
    State_140E223E0* pState;                // 0x10
};
typedef int Step_140E223E0(Run_140E223E0& tRun, const unsigned char* pStep);
extern Step_140E223E0* g_0000000141C37600[21];   // 0x0000000141C37600

struct Program_140E223E0
{
    char a00[0x20];
    const unsigned char* pCode;             // 0x20
    unsigned int nCode;                     // 0x28
    char a2C[0x24];
    Inputs_140E223E0 tInputs;               // 0x50
    char aLayout[0x20];                     // 0x60

    void sub_0000000140E223E0(void* pTarget, unsigned int nCount);   // 0x0000000140E223E0
};

// Runs the program's code over a number of elements: each step is a byte that picks a routine, which says how far to go on.
// 0x0000000140E223E0
void Program_140E223E0::sub_0000000140E223E0(void* pTarget, unsigned int nCount)
{
    if (nCount == 0)
        return;
    State_140E223E0 tState;
    const Inputs_140E223E0 tUsed = { tInputs.pData, tInputs.nCount };
    if (sub_0000000140E53820(&tState, nCount, aLayout, tUsed))
    {
        tState.nAt = 0;
        Run_140E223E0 tRun = { this, pTarget, &tState };
        const unsigned char* const pFirst = pCode;
        const unsigned int nEnd = nCode;
        while (tState.nAt < nEnd)
        {
            const unsigned char* const pStep = pFirst + tState.nAt;
            const int nByte = *pStep;
            if (nByte < 0x69 || nByte > 0x7D)
                break;
            Step_140E223E0* const pfnStep = g_0000000141C37600[(unsigned int)(nByte - 0x69)];
            tState.nAt += pfnStep(tRun, pStep);
        }
        tState.Release();
    }
}
