// std::basic_ios::clear as built without exceptions: stores the state (badbit when there is no stream buffer) and,
// when the state hits the exception mask, builds an ios_base::failure and hands it to the fatal error handler.

struct ErrorCode_1412CD220
{
    int nValue;
    const void* pCategory;
};

class Failure_1412CD220
{
public:
    Failure_1412CD220() {}
    void* pVtbl;
    const char* pWhat;
    bool bDoFree;
    int nCode;
    void* pCategory;
};

struct Fatal_140751460;
struct D2Category1412C71E0Strc;
extern D2Category1412C71E0Strc g_0000000141C48F10;   // 0x0000000141C48F10

namespace
{
struct D2Code141352880Strc
{
    int nCode;                          // 0x00
    D2Category1412C71E0Strc* pCategory; // 0x08
};

// Internal linkage so the compiler knows the call leaves rdx alone, as the linker did.
// 0x00000001412C71E0
// iblis: differs the result is written through the out pointer the by-value return uses
__declspec(noinline) D2Code141352880Strc* sub_00000001412C71E0(D2Code141352880Strc* pCode)
{
    pCode->nCode = 1;
    pCode->pCategory = &g_0000000141C48F10;
    return pCode;
}
}
Failure_1412CD220* sub_00000001412C7280(Failure_1412CD220* pThis, const char* szMessage, ErrorCode_1412CD220* pCode);   // 0x00000001412C7280
[[noreturn]] void sub_0000000140751460(Fatal_140751460* pFatal);   // 0x0000000140751460

// The failure's constructor takes the error code by reference; the code is a temporary here.
__forceinline Failure_1412CD220* MakeFailure_1412CD220(Failure_1412CD220* pFailure, const char* szMessage, const D2Code141352880Strc& tCode)
{
    return sub_00000001412C7280(pFailure, szMessage, (ErrorCode_1412CD220*)&tCode);
}

struct Ios_1412CD220
{
    char aUnk00[0x10];
    unsigned int nState;                    // 0x10
    unsigned int nExceptMask;               // 0x14
    char aUnk18[0x48 - 0x18];
    void* pStreamBuffer;                    // 0x48
};

// 0x00000001412CD220
void sub_00000001412CD220(Ios_1412CD220* pThis, unsigned int nState)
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
    Failure_1412CD220 tFailure;
    sub_0000000140751460((Fatal_140751460*)MakeFailure_1412CD220(&tFailure, szMessage, *sub_00000001412C71E0(&tCode)));
}
