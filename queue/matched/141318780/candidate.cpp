// The web server's data callback of one connection: counts the bytes, then hands the data to the connection's web
// socket, to its text protocol (chosen by the first character), or to http_parser. Returns whether to keep reading.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" int isalpha(int nChar);   // 0x00000001414F2210

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_141318780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline void DecrementUses()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nCount - 1 == 0)
                DeleteThis();
        }
    }
};
struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_141318780* pRep;               // 0x08

    SharedPtr_1400869B0() {}
    ~SharedPtr_1400869B0() { if (pRep) pRep->DecrementUses(); }
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

struct Handle_141298CD0
{
    void* pState;
    unsigned long long* Restart();   // 0x0000000141298CD0
    unsigned long long* RestartAt(const unsigned long long* pGeneration);   // 0x0000000141319890
};
struct Stats_141318780
{
    char unk0x00[0x20];
    Handle_141298CD0 tReceived;             // 0x20
    char unk0x28[8];
    Handle_141298CD0 tBytes;                // 0x30
};

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// The callable kept in a session: the target itself, or a pointer to it with the low bit set.
struct Target_141318780
{
    virtual void Slot0();
    virtual void Invoke(const int& nEvent, SharedPtr_1400869B0& tText);
};
struct Callable_141318780
{
    unsigned long long aWords[5];

    Target_141318780* Target()
    {
        if (*(unsigned char*)this & 1)
            return (Target_141318780*)(aWords[0] & ~1ull);
        return (Target_141318780*)this;
    }
    void operator()(int nEvent, SharedPtr_1400869B0& tText) { Target()->Invoke(nEvent, tText); }
};
struct Session_141318780
{
    char unk0x00[0x58];
    Callable_141318780 tCallback;           // 0x58
    char unk0x80[0x10];
    SharedPtr_1400869B0 tText;              // 0x90
};

struct http_parser_141318780
{
    char unk0x00[0x14];
    unsigned int nStatus : 31;              // 0x14
    unsigned int bUpgrade : 1;
};
struct http_parser;
struct http_parser_settings;
unsigned long long sub_000000014149F560(http_parser* pParser, const http_parser_settings* pSettings, const char* pText, unsigned long long nLength);   // 0x000000014149F560

struct WebSocket_14131C7F0;
bool sub_000000014131C7F0(WebSocket_14131C7F0* pSocket, const char* pText, unsigned long long nLength);   // 0x000000014131C7F0

struct Value_141319560
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    SharedPtr_1400869B0 tConnection;        // 0x10
    SharedPtr_1400869B0 tParser;            // 0x20
    WebSocket_14131C7F0* pSocket;           // 0x30
    void* p38;                              // 0x38
    SharedPtr_1400869B0 tSession;           // 0x40
    bool bChosen;                           // 0x50
};
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_141319560;
Value_141319560* sub_0000000141319560(Map_141319560* pMap, const String_140C2E2D0* pKey);   // 0x0000000141319560
struct Value_141319270
{
    void* p00[4];                           // 0x00
    char aTable[0x20];                      // 0x20
};
struct Map_141319270
{
    unsigned long long aWords[4];
    Value_141319270& operator[](const String_140C2E2D0& tKey);   // 0x0000000141319270
};

struct ProtocolNode_141318780
{
    ProtocolNode_141318780* pNext;          // 0x00
    char nKey;                              // 0x08
    unsigned long long aValue[1];           // 0x10
};

struct Server_141318780
{
    char unk0x000[0x18];
    const http_parser_settings* pSettings;  // 0x018
    char unk0x020[0x148 - 0x20];
    Stats_141318780* pStats;                // 0x148
    char unk0x150[8];
    Map_141319270 tPeers;                   // 0x158
    char unk0x178[0x20];
    unsigned long long nProtocolBuckets;    // 0x198
    ProtocolNode_141318780** ppProtocols;   // 0x1A0

    ProtocolNode_141318780* FindProtocol(const char& nKeyRef)
    {
        const char nKey = nKeyRef;
        if (!ppProtocols)
            return nullptr;
        unsigned long long nHash = (unsigned char)nKey;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        ProtocolNode_141318780** ppSlot = &ppProtocols[nHash & (nProtocolBuckets - 1)];
        for (ProtocolNode_141318780* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        return *ppSlot;
    }
};
SharedPtr_1400869B0* sub_0000000141319D50(SharedPtr_1400869B0* pResult, Server_141318780* pServer, const String_140C2E2D0* pPeer, const String_140C2E2D0* pName, void* pProtocol, SharedPtr_1400869B0* pConnection);   // 0x0000000141319D50
void sub_0000000141318360(void* pServer, void* pPeer, void* pName);   // 0x0000000141318360

// 0x0000000141318780
bool sub_0000000141318780(Server_141318780* pServer, const String_140C2E2D0* pPeer, const String_140C2E2D0* pName, const char* pText, unsigned long long nLength)
{
    if (pServer->pStats)
    {
        pServer->pStats->tReceived.Restart();
        pServer->pStats->tBytes.RestartAt(&nLength);
    }
    Value_141319560& tEntry = *sub_0000000141319560((Map_141319560*)pServer->tPeers[*pPeer].aTable, pName);
    if (tEntry.pSocket)
    {
        if (sub_000000014131C7F0(tEntry.pSocket, pText, nLength))
            return true;
        sub_0000000141318360(pServer, (void*)pPeer, (void*)pName);
        return false;
    }
    if (!tEntry.bChosen)
    {
        ProtocolNode_141318780* pNode = pServer->FindProtocol(*pText);
        if (pNode)
        {
            SharedPtr_1400869B0 tMade;
            sub_00000001400869B0(&tEntry.tSession, sub_0000000141319D50(&tMade, pServer, pPeer, pName, pNode->aValue, &tEntry.tConnection));
        }
        else if (!isalpha(*pText))
            return false;
        tEntry.bChosen = true;
    }
    if (Session_141318780* pSession = (Session_141318780*)tEntry.tSession.pObject)
    {
        ((String_1400357E0*)pSession->tText.pObject)->assign(pText, nLength);
        pSession->tCallback(1, pSession->tText);
        ((String_1400357E0*)pSession->tText.pObject)->assign(nullptr, 0);
        return true;
    }
    http_parser_141318780* pParser = (http_parser_141318780*)tEntry.tParser.pObject;
    if (!pParser)
        return false;
    const unsigned long long nGiven = nLength;
    const unsigned long long nParsed = sub_000000014149F560((http_parser*)pParser, pServer->pSettings, pText, nGiven);
    if (pParser->bUpgrade)
    {
        RefCount_141318780* pRep = tEntry.tParser.pRep;
        tEntry.tParser.pObject = nullptr;
        tEntry.tParser.pRep = nullptr;
        if (pRep)
            pRep->DecrementUses();
        return true;
    }
    if (nParsed != nGiven)
        return false;
    return true;
}
