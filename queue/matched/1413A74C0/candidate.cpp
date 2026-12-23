// The web server's data callback of one connection: counts the bytes, then hands the data to the connection's web
// socket, to its text protocol (chosen by the first character), or to http_parser. Returns whether to keep reading.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" int isalpha(int nChar);   // 0x0000000141580930

// A shared control block: strong and weak counts; slot 2 destroys the object, slot 3 frees the block.
struct RefCount_1413A74C0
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
struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_1413A74C0* pRep;               // 0x08

    SharedPtr_140097000() {}
    ~SharedPtr_140097000() { if (pRep) pRep->DecrementUses(); }
};
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

struct Handle_14131F280
{
    void* pState;
    unsigned long long* Restart();   // 0x000000014131F280
    unsigned long long* RestartAt(const unsigned long long* pGeneration);   // 0x00000001413A85D0
};
struct Stats_1413A74C0
{
    char unk0x00[0x20];
    Handle_14131F280 tReceived;             // 0x20
    char unk0x28[8];
    Handle_14131F280 tBytes;                // 0x30
};

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// The callable kept in a session: the target itself, or a pointer to it with the low bit set.
struct Target_1413A74C0
{
    virtual void Slot0();
    virtual void Invoke(const int& nEvent, SharedPtr_140097000& tText);
};
struct Callable_1413A74C0
{
    unsigned long long aWords[5];

    Target_1413A74C0* Target()
    {
        if (*(unsigned char*)this & 1)
            return (Target_1413A74C0*)(aWords[0] & ~1ull);
        return (Target_1413A74C0*)this;
    }
    void operator()(int nEvent, SharedPtr_140097000& tText) { Target()->Invoke(nEvent, tText); }
};
struct Session_1413A74C0
{
    char unk0x00[0x58];
    Callable_1413A74C0 tCallback;           // 0x58
    char unk0x80[0x10];
    SharedPtr_140097000 tText;              // 0x90
};

struct http_parser_1413A74C0
{
    char unk0x00[0x14];
    unsigned int nStatus : 31;              // 0x14
    unsigned int bUpgrade : 1;
};
struct http_parser;
struct http_parser_settings;
unsigned long long sub_000000014152DBA0(http_parser* pParser, const http_parser_settings* pSettings, const char* pText, unsigned long long nLength);   // 0x000000014152DBA0

struct WebSocket_1413AB650;
bool sub_00000001413AB650(WebSocket_1413AB650* pSocket, const char* pText, unsigned long long nLength);   // 0x00000001413AB650

struct Value_1413A82A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    SharedPtr_140097000 tConnection;        // 0x10
    SharedPtr_140097000 tParser;            // 0x20
    WebSocket_1413AB650* pSocket;           // 0x30
    void* p38;                              // 0x38
    SharedPtr_140097000 tSession;           // 0x40
    bool bChosen;                           // 0x50
};
struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_1413A82A0;
Value_1413A82A0* sub_00000001413A82A0(Map_1413A82A0* pMap, const String_140CA9E50* pKey);   // 0x00000001413A82A0
struct Value_1413A7FB0
{
    void* p00[4];                           // 0x00
    char aTable[0x20];                      // 0x20
};
struct Map_1413A7FB0
{
    unsigned long long aWords[4];
    Value_1413A7FB0& operator[](const String_140CA9E50& tKey);   // 0x00000001413A7FB0
};

struct ProtocolNode_1413A74C0
{
    ProtocolNode_1413A74C0* pNext;          // 0x00
    char nKey;                              // 0x08
    unsigned long long aValue[1];           // 0x10
};

struct Server_1413A74C0
{
    char unk0x000[0x18];
    const http_parser_settings* pSettings;  // 0x018
    char unk0x020[0x148 - 0x20];
    Stats_1413A74C0* pStats;                // 0x148
    char unk0x150[8];
    Map_1413A7FB0 tPeers;                   // 0x158
    char unk0x178[0x20];
    unsigned long long nProtocolBuckets;    // 0x198
    ProtocolNode_1413A74C0** ppProtocols;   // 0x1A0

    ProtocolNode_1413A74C0* FindProtocol(const char& nKeyRef)
    {
        const char nKey = nKeyRef;
        if (!ppProtocols)
            return nullptr;
        unsigned long long nHash = (unsigned char)nKey;
        nHash *= 0xff51afd7ed558ccdull;
        nHash ^= nHash >> 33;
        nHash *= 0xc4ceb9fe1a85ec53ull;
        nHash ^= nHash >> 33;
        ProtocolNode_1413A74C0** ppSlot = &ppProtocols[nHash & (nProtocolBuckets - 1)];
        for (ProtocolNode_1413A74C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
        {
            if (nKey == pNode->nKey)
                break;
            ppSlot = &pNode->pNext;
        }
        return *ppSlot;
    }
};
SharedPtr_140097000* sub_00000001413A8A90(SharedPtr_140097000* pResult, Server_1413A74C0* pServer, const String_140CA9E50* pPeer, const String_140CA9E50* pName, void* pProtocol, SharedPtr_140097000* pConnection);   // 0x00000001413A8A90
void sub_00000001413A70A0(void* pServer, void* pPeer, void* pName);   // 0x00000001413A70A0

// 0x00000001413A74C0
bool sub_00000001413A74C0(Server_1413A74C0* pServer, const String_140CA9E50* pPeer, const String_140CA9E50* pName, const char* pText, unsigned long long nLength)
{
    if (pServer->pStats)
    {
        pServer->pStats->tReceived.Restart();
        pServer->pStats->tBytes.RestartAt(&nLength);
    }
    Value_1413A82A0& tEntry = *sub_00000001413A82A0((Map_1413A82A0*)pServer->tPeers[*pPeer].aTable, pName);
    if (tEntry.pSocket)
    {
        if (sub_00000001413AB650(tEntry.pSocket, pText, nLength))
            return true;
        sub_00000001413A70A0(pServer, (void*)pPeer, (void*)pName);
        return false;
    }
    if (!tEntry.bChosen)
    {
        ProtocolNode_1413A74C0* pNode = pServer->FindProtocol(*pText);
        if (pNode)
        {
            SharedPtr_140097000 tMade;
            sub_0000000140097000(&tEntry.tSession, sub_00000001413A8A90(&tMade, pServer, pPeer, pName, pNode->aValue, &tEntry.tConnection));
        }
        else if (!isalpha(*pText))
            return false;
        tEntry.bChosen = true;
    }
    if (Session_1413A74C0* pSession = (Session_1413A74C0*)tEntry.tSession.pObject)
    {
        ((String_140035890*)pSession->tText.pObject)->assign(pText, nLength);
        pSession->tCallback(1, pSession->tText);
        ((String_140035890*)pSession->tText.pObject)->assign(nullptr, 0);
        return true;
    }
    http_parser_1413A74C0* pParser = (http_parser_1413A74C0*)tEntry.tParser.pObject;
    if (!pParser)
        return false;
    const unsigned long long nGiven = nLength;
    const unsigned long long nParsed = sub_000000014152DBA0((http_parser*)pParser, pServer->pSettings, pText, nGiven);
    if (pParser->bUpgrade)
    {
        RefCount_1413A74C0* pRep = tEntry.tParser.pRep;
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
