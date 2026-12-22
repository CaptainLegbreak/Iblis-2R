// std::basic_ios::clear as built without exceptions: stores the state (badbit when there is no stream buffer) and,
// when the state hits the exception mask, builds an ios_base::failure and hands it to the fatal error handler.

struct ErrorCode_141358570
{
    int nValue;
    const void* pCategory;
};

class Failure_141358570
{
public:
    Failure_141358570() {}
    void* pVtbl;
    const char* pWhat;
    bool bDoFree;
    int nCode;
    void* pCategory;
};

struct Fatal_1407C1FA0;
struct D2Category141352880Strc;
extern D2Category141352880Strc g_0000000141D38100;   // 0x0000000141D38100

namespace
{
struct D2Code141352880Strc
{
    int nCode;                          // 0x00
    D2Category141352880Strc* pCategory; // 0x08
};

// Internal linkage so the compiler knows the call leaves rdx alone, as the linker did.
// 0x0000000141352880
// iblis: differs the result is written through the out pointer the by-value return uses
__declspec(noinline) D2Code141352880Strc* sub_0000000141352880(D2Code141352880Strc* pCode)
{
    pCode->nCode = 1;
    pCode->pCategory = &g_0000000141D38100;
    return pCode;
}
}
Failure_141358570* sub_0000000141352920(Failure_141358570* pThis, const char* szMessage, ErrorCode_141358570* pCode);   // 0x0000000141352920
[[noreturn]] void sub_00000001407C1FA0(Fatal_1407C1FA0* pFatal);   // 0x00000001407C1FA0

// The failure's constructor takes the error code by reference; the code is a temporary here.
__forceinline Failure_141358570* MakeFailure_141358570(Failure_141358570* pFailure, const char* szMessage, const D2Code141352880Strc& tCode)
{
    return sub_0000000141352920(pFailure, szMessage, (ErrorCode_141358570*)&tCode);
}

struct Ios_141358570
{
    char aUnk00[0x10];
    unsigned int nState;                    // 0x10
    unsigned int nExceptMask;               // 0x14
    char aUnk18[0x48 - 0x18];
    void* pStreamBuffer;                    // 0x48
};

// 0x0000000141358570
void sub_0000000141358570(Ios_141358570* pThis, unsigned int nState)
{
    nState = (nState | (pThis->pStreamBuffer ? 0 : 4)) & 0x17;
    pThis->nState = nState;
    nState &= pThis->nExceptMask;
    if (!nState)
        return;
    const char* szMessage;
    if (nState & 4)
        szMessage = "ios_base::badbit set";
    else if (nState & 2)
        szMessage = "ios_base::failbit set";
    else
        szMessage = "ios_base::eofbit set";
    D2Code141352880Strc tCode;
    Failure_141358570 tFailure;
    sub_00000001407C1FA0((Fatal_1407C1FA0*)MakeFailure_141358570(&tFailure, szMessage, *sub_0000000141352880(&tCode)));
}
