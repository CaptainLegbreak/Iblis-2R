extern "C" __declspec(dllimport) int __stdcall setsockopt(unsigned long long s, int nLevel, int nOption, const char* pValue, int nLength);

// Turns on address reuse (SOL_SOCKET, SO_REUSEADDR) for the socket; nonzero when the call failed.
// The option value lives in the unused first argument's slot, as in the original.
// 0x00000001415081B0
int sub_00000001415081B0(unsigned long long nValue, unsigned long long hSocket)
{
    *reinterpret_cast<int*>(&nValue) = 1;
    return setsockopt(hSocket, 0xFFFF, 4, reinterpret_cast<const char*>(&nValue), 4) == -1;
}
