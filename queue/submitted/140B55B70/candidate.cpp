// The Debug build's source for this function (Iblis-2R-Debug 0x1437D0350) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

extern "C" __declspec(dllimport) void* __stdcall GetWindow(void*, int);
extern "C" __declspec(dllimport) int __stdcall IsWindowVisible(void*);
extern "C" __declspec(dllimport) void __stdcall ShowWindow(void*, int);

// 0x0000000140B55B70
int sub_0000000140B55B70(void* hwnd, void* pArg2)
{
    if (!GetWindow(hwnd, 4) && IsWindowVisible(hwnd))
    {
        ShowWindow(hwnd, 6);
    }
    return 1;
}
