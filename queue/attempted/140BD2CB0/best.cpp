#include <malloc.h>
struct _RUNTIME_FUNCTION;
struct _UNWIND_HISTORY_TABLE;
struct _KNONVOLATILE_CONTEXT_POINTERS;

struct Context_140BD2CB0
{
    char _unk0x00[0x30];
    unsigned long ContextFlags;         // 0x30
    char _unk0x34[0x98 - 0x34];
    unsigned long long Rsp;             // 0x98
    char _unk0xA0[0xF8 - 0xA0];
    unsigned long long Rip;             // 0xF8
    char _unk0x100[0x4D0 - 0x100];
};

struct ExceptionRecord_140BD2CB0
{
    unsigned long ExceptionCode;        // 0x00
    unsigned long ExceptionFlags;       // 0x04
    ExceptionRecord_140BD2CB0* ExceptionRecord;   // 0x08
    unsigned long long ExceptionAddress;          // 0x10
    unsigned long NumberParameters;     // 0x18
    char _unk0x1C[0xA0 - 0x1C];
};

// A synthetic exception for a report: the pointers pair, the record, and the context of the caller's caller.
struct Report_140BD2CB0
{
    ExceptionRecord_140BD2CB0* pRecord;     // 0x00
    Context_140BD2CB0* pContext;            // 0x08
    ExceptionRecord_140BD2CB0 tRecord;      // 0x10
    Context_140BD2CB0 tContext;             // 0xB0
};

extern "C" __declspec(dllimport) void __stdcall RtlCaptureContext(Context_140BD2CB0* ContextRecord);
extern "C" __declspec(dllimport) _RUNTIME_FUNCTION* __stdcall RtlLookupFunctionEntry(unsigned long long ControlPc,
    unsigned long long* ImageBase, _UNWIND_HISTORY_TABLE* HistoryTable);
extern "C" __declspec(dllimport) void* __stdcall RtlVirtualUnwind(unsigned long HandlerType, unsigned long long ImageBase,
    unsigned long long ControlPc, _RUNTIME_FUNCTION* FunctionEntry, Context_140BD2CB0* ContextRecord, void** HandlerData,
    unsigned long long* EstablisherFrame, _KNONVOLATILE_CONTEXT_POINTERS* ContextPointers);

extern const unsigned int g_0000000141789EA4;   // 0x0000000141789EA4

// Captures the current context, unwinds it two frames, and fills in a breakpoint-style record at that address.
// 0x0000000140BD2CB0
Report_140BD2CB0* sub_0000000140BD2CB0(Report_140BD2CB0* self)
{
    void* pScratch = _alloca(g_0000000141789EA4);
    Context_140BD2CB0* pContext = &self->tContext;
    RtlCaptureContext(pContext);
    __try
    {
        for (int i = 0; i < 2; ++i)
        {
            unsigned long long nImageBase;
            void* pHandlerData;
            unsigned long long nEstablisherFrame;
            _RUNTIME_FUNCTION* pEntry = RtlLookupFunctionEntry(pContext->Rip, &nImageBase, nullptr);
            if (pEntry)
                RtlVirtualUnwind(0, nImageBase, pContext->Rip, pEntry, pContext, &pHandlerData, &nEstablisherFrame, nullptr);
            else if ((pContext->ContextFlags & 0x100001) == 0x100001)
            {
                pContext->Rip = *reinterpret_cast<unsigned long long*>(pContext->Rsp);
                pContext->Rsp += 8;
            }
        }
    }
    __except (1)
    {
    }
    self->pRecord = &self->tRecord;
    self->pContext = pContext;
    self->tRecord.ExceptionCode = 0xC0000420;
    self->tRecord.ExceptionFlags = 0;
    self->tRecord.ExceptionRecord = nullptr;
    self->tRecord.ExceptionAddress = pContext->Rip;
    self->tRecord.NumberParameters = 0;
    return self;
}
