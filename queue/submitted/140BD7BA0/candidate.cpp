#include <setjmp.h>
extern "C" int __cdecl _setjmp(jmp_buf _Buf); // 0x00000001415AAA30
// iblis: differs setjmp() compiles to a call of _setjmp, which the linker resolves to __intrinsic_setjmpex
typedef int (*Callback_140BD7BA0)(void* pContext, void* pBuffer, int nSize);
struct Decoder_140BD7BA0 {
    void* pSource;
    void* pDest;
    void* pOutput;
    int nOutput;
    int nUnk1C;
    int nState;
    jmp_buf tJump;
    Callback_140BD7BA0 pfnFlush;
    void* pFlushContext;
    int nPending;
    int bOk;
    unsigned char aBuffer[0x1000];
};
struct Job_140BD7BA0 {
    int* pnOutput;
    void* pUnk08;
    void** ppOutput;
    void* pUnk18;
    Decoder_140BD7BA0 tDecoder;
};
int sub_0000000140BD78D0(Decoder_140BD7BA0* pDecoder); // 0x140BD78D0

// 0x140BD7BA0
int sub_0000000140BD7BA0(void* pSource, void* pDest, Callback_140BD7BA0 pfnFlush, void* pFlushContext)
{
    Job_140BD7BA0 tJob;
    tJob.ppOutput = nullptr;
    tJob.pnOutput = nullptr;
    tJob.tDecoder.pSource = pSource;
    tJob.tDecoder.pDest = pDest;
    tJob.tDecoder.nOutput = 0;
    tJob.tDecoder.nUnk1C = 0;
    tJob.tDecoder.nState = 0;
    tJob.tDecoder.nPending = 0;
    tJob.tDecoder.bOk = 1;
    tJob.tDecoder.pfnFlush = pfnFlush;
    tJob.tDecoder.pFlushContext = pFlushContext;
    int nResult;
    if (setjmp(tJob.tDecoder.tJump))
        nResult = 2;
    else
        nResult = sub_0000000140BD78D0(&tJob.tDecoder);
    if (tJob.pnOutput)
        *tJob.pnOutput = tJob.tDecoder.nOutput;
    if (tJob.ppOutput)
        *tJob.ppOutput = tJob.tDecoder.nOutput ? tJob.tDecoder.pOutput : nullptr;
    if (nResult != 1 && tJob.tDecoder.nPending && tJob.tDecoder.pfnFlush(tJob.tDecoder.pFlushContext, tJob.tDecoder.aBuffer, tJob.tDecoder.nPending) && nResult == 0)
        nResult = 1;
    return nResult;
}
