// Creates the manual-reset, initially unsignalled, unnamed event that the object waits on.

struct _SECURITY_ATTRIBUTES;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(_SECURITY_ATTRIBUTES* lpEventAttributes, int bManualReset,
                                                              int bInitialState, const wchar_t* lpName);

struct EventHolder
{
    void* hEvent;
};

// 0x000000014077F810
void sub_000000014077F810(EventHolder* pHolder)
{
    pHolder->hEvent = CreateEventA(nullptr, 1, 0, nullptr);
}
