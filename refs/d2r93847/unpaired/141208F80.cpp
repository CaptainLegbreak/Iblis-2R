// True when the window has the keyboard focus (GetFocus).

extern "C" __declspec(dllimport) void* __stdcall GetFocus();

// 0x0000000141208F80
bool sub_0000000141208F80(void* hWnd)
{
    return GetFocus() == hWnd;
}
