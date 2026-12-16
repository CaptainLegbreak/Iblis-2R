void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct NetworkState_140C21D00
{
    char aData[0x10];
};

struct NetworkStateManager_140C21D00
{
    NetworkState_140C21D00 tConnected;     // 0x000 (state 3: the manager itself)
};

// Returns the state object for a network state: state 0 at 0x1A0, 1 at 0x220, 2 at 0x48, 3 is the manager itself;
// any other state is logged and gives null.
// 0x0000000140C21D00
void* sub_0000000140C21D00(NetworkStateManager_140C21D00* pThis, int nState)
{
    void* pResult = 0;
    switch (nState)
    {
    case 0:
        pResult = reinterpret_cast<char*>(pThis) + 0x1A0; break;
    case 1:
        pResult = reinterpret_cast<char*>(pThis) + 0x220; break;
    case 2:
        pResult = reinterpret_cast<char*>(pThis) + 0x48; break;
    case 3:
        pResult = pThis; break;
    default:
        sub_0000000140BD1C10("\"NetworkStateManager\"", 4, "<>", 0, "GetNetworkStateObject -- Unhandled Network State: %d", nState);
    }
    return pResult;
}
