struct _RUNTIME_FUNCTION;
struct _UNWIND_HISTORY_TABLE;
struct _KNONVOLATILE_CONTEXT_POINTERS;

struct Context_140B5B2D0
{
    char _unk0x00[0x98];
    unsigned long long Rsp;             // 0x98
    char _unk0xA0[0xF8 - 0xA0];
    unsigned long long Rip;             // 0xF8
};

extern "C" __declspec(dllimport) _RUNTIME_FUNCTION* __stdcall RtlLookupFunctionEntry(unsigned long long ControlPc,
    unsigned long long* ImageBase, _UNWIND_HISTORY_TABLE* HistoryTable);
extern "C" __declspec(dllimport) void* __stdcall RtlVirtualUnwind(unsigned long HandlerType, unsigned long long ImageBase,
    unsigned long long ControlPc, _RUNTIME_FUNCTION* FunctionEntry, Context_140B5B2D0* ContextRecord, void** HandlerData,
    unsigned long long* EstablisherFrame, _KNONVOLATILE_CONTEXT_POINTERS* ContextPointers);

// Unwinds one frame of a captured context and reports whether the new instruction pointer can be read; any fault
// while unwinding or reading counts as a failed step.
// 0x0000000140B5B2D0
int sub_0000000140B5B2D0(Context_140B5B2D0* pContext)
{
    volatile char cProbe;
    __try
    {
        unsigned long long nImageBase = 0;
        void* pHandlerData;
        unsigned long long nEstablisherFrame;
        _RUNTIME_FUNCTION* pEntry = RtlLookupFunctionEntry(pContext->Rip, &nImageBase, nullptr);
        if (!pEntry)
        {
            pContext->Rip = *reinterpret_cast<unsigned long long*>(pContext->Rsp);
            pContext->Rsp += 8;
        }
        else
        {
            RtlVirtualUnwind(0, nImageBase, pContext->Rip, pEntry, pContext, &pHandlerData, &nEstablisherFrame, nullptr);
        }
        if (pContext->Rip == 0 || pContext->Rip == ~0ull)
            return 0;
        // non-original: the volatile read of Rip stands in for whatever kept the compiler from reusing the value
        // it just compared; the original reloads it for the probe
        cProbe = *reinterpret_cast<const char*>(*reinterpret_cast<volatile unsigned long long*>(&pContext->Rip));
    }
    __except (1)
    {
        return 0;
    }
    return 1;
}
