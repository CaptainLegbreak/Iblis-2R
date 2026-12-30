#include <windows.h>
#include <malloc.h>

// Makes the exception record and the context for a report without an exception: the caller's caller, two frames up.
struct ExceptionReport
{
    EXCEPTION_POINTERS tPointers;       // 0x000
    EXCEPTION_RECORD tRecord;           // 0x010
    CONTEXT tContext;                   // 0x0B0
};

// Volatile: a constant in read-only data, which the original still loads, by itself, before it widens the value.
extern const volatile unsigned int g_000000014169C9B0;   // 0x000000014169C9B0

// 0x0000000140B580C0
EXCEPTION_POINTERS* sub_0000000140B580C0(ExceptionReport* pReport)
{
    // Volatile: the original writes the address to the frame and nothing ever reads it there.
    void* volatile pStack = _alloca(g_000000014169C9B0);
    CONTEXT* pContext = &pReport->tContext;
    RtlCaptureContext(pContext);
    __try
    {
        for (unsigned int i = 0; i < 2; ++i)
        {
            DWORD64 nImageBase;
            PRUNTIME_FUNCTION pFunction = RtlLookupFunctionEntry(pReport->tContext.Rip, &nImageBase, nullptr);
            if (pFunction)
            {
                void* pHandlerData;
                DWORD64 nEstablisher;
                RtlVirtualUnwind(0, nImageBase, pReport->tContext.Rip, pFunction, pContext, &pHandlerData, &nEstablisher, nullptr);
            }
            else if ((pReport->tContext.ContextFlags & CONTEXT_CONTROL) == CONTEXT_CONTROL)
            {
                pReport->tContext.Rip = *(DWORD64*)pReport->tContext.Rsp;
                pReport->tContext.Rsp += 8;
            }
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
    pReport->tPointers.ExceptionRecord = &pReport->tRecord;
    pReport->tPointers.ContextRecord = pContext;
    pReport->tRecord.ExceptionCode = 0xC0000420;
    pReport->tRecord.ExceptionFlags = 0;
    pReport->tRecord.ExceptionRecord = nullptr;
    pReport->tRecord.ExceptionAddress = (void*)pReport->tContext.Rip;
    pReport->tRecord.NumberParameters = 0;
    return &pReport->tPointers;
}
