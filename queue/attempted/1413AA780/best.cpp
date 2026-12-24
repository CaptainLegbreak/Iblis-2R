// Creates the TLS backend for the configured kind (OpenSSL is not built in, so asking for it logs and fails),
// replacing any previous one; remembers the configuration's context. Returns whether a backend exists.
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Backend_1413AA780
{
    virtual ~Backend_1413AA780();
};
struct BackendPtr_1413AA780
{
    Backend_1413AA780* pBackend;
    BackendPtr_1413AA780() : pBackend(nullptr) {}
};
struct Config_1413AA780
{
    int nKind;                              // 0x00
    char aUnk04[0x3C];
    void* pContext;                         // 0x40
};
BackendPtr_1413AA780 sub_00000001413AB190(const Config_1413AA780* pConfig, const int* pVersion);   // 0x00000001413AB190
struct Tls_1413AA780
{
    char aUnk00[0x8];
    Backend_1413AA780* pBackend;            // 0x08
    void* pContext;                         // 0x10

    bool Init(const Config_1413AA780* pConfig, int nVersion);
};
// 0x00000001413AA780
bool Tls_1413AA780::Init(const Config_1413AA780* pConfig, int nVersion)
{
    if (pBackend)
        return false;
    Backend_1413AA780* pNew;
    switch (pConfig->nKind)
    {
    case 0:
    case 2:
        pNew = sub_00000001413AB190(pConfig, &nVersion).pBackend;
        break;
    case 1:
        if (nVersion && nVersion <= 4)
            sub_0000000140B57020("cross_ssl", 4, "<>", 0, "%s", "OpenSSL solution not available");
        pNew = nullptr;
        break;
    default:
        pNew = nullptr;
        break;
    }
    Backend_1413AA780* pOld = pBackend;
    pBackend = pNew;
    if (pOld)
        delete pOld;
    pContext = pConfig->pContext;
    return pBackend != nullptr;
}
