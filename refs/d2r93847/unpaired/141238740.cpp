// True when the text parses as an IPv6 address (inet_pton with AF_INET6).

extern "C" __declspec(dllimport) int __stdcall inet_pton(int nFamily, const char* szAddress, void* pAddress);

// 0x0000000141238740
bool sub_0000000141238740(const char* szAddress, void* pAddress)
{
    return inet_pton(23, szAddress, pAddress) == 1;
}
