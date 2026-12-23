struct Request_140B4C6C0;
typedef void (*Callback_140B4C580)(Request_140B4C6C0*);
struct Executor_140B4C580
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(Callback_140B4C580 pfn, Request_140B4C6C0* pRequest);
};
struct Link_140B3EBB0 { char aUnk00[0xA00]; Executor_140B4C580* pExecutor; };
struct Request_140B4C6C0
{
    char aUnk00[0x10];
    Link_140B3EBB0* pContext;        // 0x10
    char aUnk18[0x1A];
    unsigned char bSkip;             // 0x32
    char aUnk33[0xD];
    unsigned char nState;            // 0x40
    char aUnk41[0x2F];
    unsigned char nMode;             // 0x70
    char aUnk71[0xF];
    unsigned char bBaseBusy;         // 0x80
    unsigned char nBaseError;        // 0x81
    char aUnk82[0xE];
    unsigned char bPatchBusy;        // 0x90
    unsigned char nPatchError;       // 0x91
};
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140B4C4F0(Request_140B4C6C0* pRequest, unsigned char nState);   // 0x0000000140B4C4F0
void sub_0000000140B4C940(Request_140B4C6C0* pRequest);   // 0x0000000140B4C940

// Once the base file and the patch file have both arrived: finishes with the first error (logging each), finishes as
// skipped, or moves to state 2 and applies the patch now (mode 3) or on the context's executor.
// 0x0000000140B4C580
void sub_0000000140B4C580(Request_140B4C6C0* pThis)
{
    if (pThis->bBaseBusy || pThis->bPatchBusy)
        return;
    if (pThis->bSkip)
    {
        sub_0000000140B4C4F0(pThis, 2);
        return;
    }
    if (pThis->nBaseError || pThis->nPatchError)
    {
        if (pThis->nBaseError)
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read base file for patching. Error (%u): %s", pThis->nBaseError, ((const char* const*)g_0000000141D1C640)[pThis->nBaseError]);
        if (pThis->nPatchError)
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to download patch file for patching. Error (%u): %s", pThis->nPatchError, ((const char* const*)g_0000000141D1C640)[pThis->nPatchError]);
        sub_0000000140B4C4F0(pThis, pThis->nBaseError ? pThis->nBaseError : pThis->nPatchError);
        return;
    }
    pThis->nState = 2;
    if (pThis->nMode == 3)
    {
        sub_0000000140B4C940(pThis);
        return;
    }
    pThis->pContext->pExecutor->Post(sub_0000000140B4C940, pThis);
}
