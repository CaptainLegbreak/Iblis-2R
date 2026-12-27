// The Debug build's source for this function (Iblis-2R-Debug 0x1437D13D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

extern "C" __declspec(dllimport) void ShellExecuteW(int, void*, void*, int, void*, int);

// 0x0000000140B56060
int sub_0000000140B56060(void* pArg2, int msg, void* pArg4)
{
    if (msg == 3 || msg == 9)
        ShellExecuteW(0, (void*)L"open", (void*)L"https://xkcd.com/2200/", 0, nullptr, 1);
    return 0;
}
