// True in a remote (terminal services) session: GetSystemMetrics(SM_REMOTESESSION).

extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int nIndex);

// 0x0000000141236B90
bool sub_0000000141236B90()
{
    return GetSystemMetrics(0x1000) != 0;
}
