extern "C" __declspec(dllimport) int __stdcall setsockopt(unsigned long long nSocket, int nLevel, int nName, const char* pValue, int nLength);
extern "C" __declspec(dllimport) unsigned int __stdcall htonl(unsigned int nValue);
extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short nValue);
extern "C" __declspec(dllimport) int __stdcall bind(unsigned long long nSocket, const struct SockAddr* pAddress, int nLength);
extern "C" __declspec(dllimport) int __stdcall listen(unsigned long long nSocket, int nBacklog);
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();

struct IPv6 { unsigned char a[16]; };
// An address: IPv4 (1), IPv6 (2) or none yet (0).
struct Address
{
    union
    {
        unsigned int nIPv4;
        IPv6 tIPv6;
    };
    int nKind;                              // 0x10
};
struct SockAddr4
{
    unsigned short nFamily;
    unsigned short nPort;
    unsigned int nAddress;
    char aZero[8];
};
struct SockAddr6
{
    unsigned short nFamily;
    unsigned short nPort;
    unsigned int nFlow;
    IPv6 tAddress;
    unsigned int nScope;
};
struct BindFlags
{
    bool bLocal;
    bool bReuse;
    BindFlags(bool bFirst, bool bSecond) : bLocal(bFirst), bReuse(bSecond) {}
};

inline void SetOption(unsigned long long nSocket, int nName, int nValue)
{
    setsockopt(nSocket, 0xFFFF, nName, reinterpret_cast<const char*>(&nValue), sizeof(nValue));
}

// Binds a socket to an address and a port, and starts listening when it is a stream; 0, or the error.
// 0x000000014081BF00
int sub_000000014081BF00(unsigned long long nSocket, int nType, unsigned short nPort, BindFlags tFlags, Address* pAddress)
{
    if (nSocket == ~0ull)
        return 22;
    const BindFlags tUse = tFlags;
    if (tUse.bReuse)
        SetOption(nSocket, 4, 1);
    if (pAddress->nKind == 0)
    {
        pAddress->nKind = 1;
        pAddress->nIPv4 = htonl(tUse.bLocal ? 0x7F000001 : 0);
    }
    const SockAddr* pBind = nullptr;
    int nLength = 0;
    switch (pAddress->nKind)
    {
    case 1:
    {
        SockAddr4 tFour = {};
        pBind = reinterpret_cast<const SockAddr*>(&tFour);
        tFour.nFamily = 2;
        tFour.nPort = htons(nPort);
        if (!nPort && nType == 1)
            SetOption(nSocket, 0x3005, 1);
        tFour.nAddress = pAddress->nIPv4;
        nLength = sizeof(tFour);
        break;
    }
    case 2:
    {
        SockAddr6 tSix = {};
        pBind = reinterpret_cast<const SockAddr*>(&tSix);
        tSix.nFamily = 23;
        tSix.nPort = htons(nPort);
        if (!nPort && nType == 1)
            SetOption(nSocket, 0x3005, 1);
        tSix.tAddress = pAddress->tIPv6;
        nLength = sizeof(tSix);
        break;
    }
    }
    if (bind(nSocket, pBind, nLength) < 0)
        return WSAGetLastError();
    if (nType == 0 && listen(nSocket, 10000) < 0)
        return WSAGetLastError();
    return 0;
}
