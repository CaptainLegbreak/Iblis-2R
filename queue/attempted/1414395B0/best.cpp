// Creates the TLS backend for the configured kind (OpenSSL is not built in, so asking for it logs and fails),
// replacing any previous one; remembers the configuration's context. Returns whether a backend exists.
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct Backend_1414395B0
{
    virtual ~Backend_1414395B0();
};
struct BackendPtr_1414395B0
{
    Backend_1414395B0* pBackend;
    BackendPtr_1414395B0() : pBackend(nullptr) {}
};
struct Config_1414395B0
{
    int nKind;                              // 0x00
    char aUnk04[0x3C];
    void* pContext;                         // 0x40
};
BackendPtr_1414395B0 sub_0000000141439FC0(const Config_1414395B0* pConfig, const int* pVersion);   // 0x0000000141439FC0
struct Tls_1414395B0
{
    char aUnk00[0x8];
    Backend_1414395B0* pBackend;            // 0x08
    void* pContext;                         // 0x10

    bool Init(const Config_1414395B0* pConfig, int nVersion);
};
// 0x00000001414395B0
bool Tls_1414395B0::Init(const Config_1414395B0* pConfig, int nVersion)
{
    if (pBackend)
        return false;
    Backend_1414395B0* pNew;
    switch (pConfig->nKind)
    {
    case 0:
    case 2:
        pNew = sub_0000000141439FC0(pConfig, &nVersion).pBackend;
        break;
    case 1:
        if (nVersion && nVersion <= 4)
            sub_0000000140BD1C10("cross_ssl", 4, "<>", 0, "%s", "OpenSSL solution not available");
        pNew = nullptr;
        break;
    default:
        pNew = nullptr;
        break;
    }
    Backend_1414395B0* pOld = pBackend;
    pBackend = pNew;
    if (pOld)
        delete pOld;
    pContext = pConfig->pContext;
    return pBackend != nullptr;
}
