// Creates the manual-reset, initially unsignalled, unnamed event that the object waits on.

struct _SECURITY_ATTRIBUTES;
extern "C" __declspec(dllimport) void* __stdcall CreateEventW(_SECURITY_ATTRIBUTES* lpEventAttributes, int bManualReset,
                                                              int bInitialState, const wchar_t* lpName);

struct EventHolder
{
    void* hEvent;
};

// 0x00000001407F0930
void sub_00000001407F0930(EventHolder* pHolder)
{
    pHolder->hEvent = CreateEventW(nullptr, 1, 0, nullptr);
}
