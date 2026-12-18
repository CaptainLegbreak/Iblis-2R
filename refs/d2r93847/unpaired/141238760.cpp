// True when the text parses as an IPv4 address (inet_pton with AF_INET).

extern "C" __declspec(dllimport) int __stdcall inet_pton(int nFamily, const char* szAddress, void* pAddress);

// 0x0000000141238760
bool sub_0000000141238760(const char* szAddress, void* pAddress)
{
    return inet_pton(2, szAddress, pAddress) == 1;
}
