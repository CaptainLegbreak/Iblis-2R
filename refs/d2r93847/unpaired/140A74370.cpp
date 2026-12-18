// Event wrapper constructor: creates an unnamed auto-reset event in the given initial state and registers it
// (0x140A3FEE0). Written from the disassembly.

struct sub_0000000140A74370_Event
{
    void* hEvent;                                    // +0x00
};

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* pEventAttributes, int bManualReset, int bInitialState, const char* szName);
void sub_0000000140A3FEE0();   // 0x0000000140A3FEE0

// 0x0000000140A74370
sub_0000000140A74370_Event* sub_0000000140A74370(sub_0000000140A74370_Event* pEvent, bool bInitialState)
{
    pEvent->hEvent = CreateEventA(nullptr, 0, bInitialState, nullptr);
    sub_0000000140A3FEE0();
    return pEvent;
}
