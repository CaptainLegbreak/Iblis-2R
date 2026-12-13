// std::basic_ios::clear as built without exceptions: stores the state (badbit when there is no stream buffer) and,
// when the state hits the exception mask, builds an ios_base::failure and hands it to the fatal error handler.

struct ErrorCode_141358570
{
    int nValue;
    const void* pCategory;
};

struct Failure_141358570
{
    void* aData[5];
};

struct Fatal_1407C1FA0;
ErrorCode_141358570* sub_0000000141352880(ErrorCode_141358570* pOut);   // 0x0000000141352880
// iblis: differs this caller receives the error code through the hidden return pointer
Failure_141358570* sub_0000000141352920(Failure_141358570* pThis, const char* szMessage, ErrorCode_141358570* pCode);   // 0x0000000141352920
[[noreturn]] void sub_00000001407C1FA0(Fatal_1407C1FA0* pFatal);   // 0x00000001407C1FA0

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
    ErrorCode_141358570 tCode;
    Failure_141358570 tFailure;
    sub_00000001407C1FA0((Fatal_1407C1FA0*)sub_0000000141352920(&tFailure, szMessage, sub_0000000141352880(&tCode)));
}
