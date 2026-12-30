// iblis: std:c++17
#include <new>
extern "C" unsigned long long strlen(const char* szText);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
__forceinline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
// Blizzard's string with its 16-byte inline buffer.
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Bits { unsigned long long n : 63; unsigned long long b : 1; };
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        reinterpret_cast<Bits&>(nCapacity).n = 15; reinterpret_cast<Bits&>(nCapacity).b = 1;
        *pData = 0;
    }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    void* assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void assign(const char* szText)
    {
        unsigned long long nLength;
        if (*szText)
            nLength = strlen(szText);
        else
            nLength = 0;
        assign(szText, nLength);
    }
};
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline String_1400357E0* GetEmptyStringAlreadyInited() { return reinterpret_cast<String_1400357E0*>(g_0000000141CFBD30); }
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
__forceinline String_1400357E0* CreateString()
{
    void* const p = GetAllocator()->Allocate(sizeof(String_1400357E0), 0x10);
    if (!p)
        return nullptr;
    return ::new (p) String_1400357E0;
}
// A text that frees itself.
struct Text : String_1400357E0
{
    Text(const Text& t);
    Text() {}
    ~Text()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
extern const char g_0000000141723B38[];   // 0x0000000141723B38
struct Msg_0000000141310620;
bool sub_0000000140A04420(Msg_0000000141310620* pMessage, String_1400357E0* pText);   // 0x0000000140A04420
struct Message_140BFA670;
void sub_0000000140BFA670(Message_140BFA670* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BFA670
// A message as bytes; nothing when it can't be written.
struct Serialized : Text
{
    __forceinline explicit Serialized(const void* pMessage)
    {
        if (!sub_0000000140A04420(const_cast<Msg_0000000141310620*>(static_cast<const Msg_0000000141310620*>(pMessage)), this))
        {
            pData[0] = 0;
            nSize = 0;
        }
    }
};
struct Object_141395B80
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    int nService;                           // 0x38
    int nMethod;                            // 0x3c
    String_1400357E0* pPayload;             // 0x40

    Object_141395B80() : pVtbl(g_0000000141723B38)
    {
        GetEmptyString();
        nCachedSize = 0;
        nService = 0;
        nMethod = 0;
        pPayload = GetEmptyStringAlreadyInited();
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Object_141395B80();   // 0x0000000141395BE0
    void set_service(int n) { aHasBits[0] |= 1; nService = n; }
    void set_method(int n) { aHasBits[0] |= 2; nMethod = n; }
};
struct Key_1400845E0;
struct Iterator_1400845E0
{
    void* node;
    void** bucket;
    void** end;
    Iterator_1400845E0(void* n, void** b, void** e) : node(n), bucket(b), end(e) {}
};
struct Map_1400845E0
{
    unsigned long long capacity;
    void** buckets;
    unsigned long long count;
    float fMaxLoad;
    Iterator_1400845E0 Find(const Key_1400845E0& key) const;   // 0x00000001400845E0
};
// A host and port, handed over and destroyed by the callee.
struct AddressIn
{
    int nKind;                              // 0x00
    String_1400357E0 tHost;                 // 0x08
    unsigned int nAddress;                  // 0x30
    unsigned short nPort;                   // 0x34

    __forceinline AddressIn(const AddressIn& t) : nKind(t.nKind), tHost(t.tHost), nAddress(t.nAddress), nPort(t.nPort) {}
    ~AddressIn();
};
// A player and where to reach them.
struct Player
{
    Player* pNext;                          // 0x00
    String_1400357E0 tName;                 // 0x08
    AddressIn tAddress;                     // 0x30
};
struct Iterator
{
    Player* pNode;                          // 0x00
    Player** ppBucket;                      // 0x08
    Player** ppEnd;                         // 0x10

    __forceinline void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    __forceinline Player& operator*() const { return *pNode; }
    __forceinline bool operator!=(const Iterator& t) const { return pNode != t.pNode; }
    __forceinline Iterator& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        SkipEmpty();
        return *this;
    }
};
struct Players : Map_1400845E0
{
    __forceinline Player** Buckets() const { return reinterpret_cast<Player**>(buckets); }
    __forceinline Iterator begin() const
    {
        Iterator it;
        if (!buckets)
        {
            it.pNode = nullptr; it.ppBucket = Buckets() + capacity; it.ppEnd = Buckets() + capacity;
            return it;
        }
        it.ppBucket = Buckets();
        it.ppEnd = Buckets() + capacity;
        it.pNode = *it.ppBucket;
        if (!it.pNode)
            it.SkipEmpty();
        return it;
    }
    __forceinline Iterator end() const { Iterator it; it.pNode = nullptr; it.ppBucket = Buckets() + capacity; it.ppEnd = Buckets() + capacity; return it; }
};
struct ISocket
{
    virtual void Slot0();
    virtual void Send(AddressIn tAddress, const char* pData, unsigned long long nSize);
};
struct Request
{
    int n00;                                // 0x00
    int nService;                           // 0x04
    int nMethod;                            // 0x08
    const void* pMessage;                   // 0x10
    char a18[0x68 - 0x18];
    String_1400357E0 tTo;                   // 0x68  empty: everybody
};
struct Lobby
{
    char a00[0x10];
    Players tPlayers;                       // 0x10
    char a30[0x40 - 0x30];
    ISocket* pSocket;                       // 0x40

    __forceinline void SendV(const AddressIn& a, const char* p, unsigned long long n) { pSocket->Send(a, p, n); }
    __forceinline void Send1(const AddressIn& a, const String_1400357E0& t) { SendV(a, t.pData, t.nSize); }
    __forceinline void Send2(const AddressIn& a, const String_1400357E0& t) { const char* const p = t.pData; const unsigned long long n = t.nSize; pSocket->Send(a, p, n); }
    __forceinline void Send3(const AddressIn& a, const String_1400357E0& t) { ISocket* const s = pSocket; const unsigned long long n = t.nSize; const char* const p = t.pData; s->Send(a, p, n); }
    void sub_00000001412E9030(const Request& tRequest);
};

// Sends a request to one player, or to everybody when it names none.
// 0x00000001412E9030
void Lobby::sub_00000001412E9030(const Request& tRequest)
{
    Object_141395B80 tMessage;
    tMessage.set_service(tRequest.nService);
    tMessage.set_method(tRequest.nMethod);
    sub_0000000140BFA670(reinterpret_cast<Message_140BFA670*>(&tMessage), reinterpret_cast<const ProtoString_14132B2C0*>(&static_cast<const Serialized&>(Serialized(tRequest.pMessage))));
    const Serialized tBytes(&tMessage);
    if (tRequest.tTo.nSize == 0)
    {
        const Iterator itEnd = tPlayers.end();
        for (Iterator it = tPlayers.begin(); it != itEnd; ++it)
            Send1((*it).tAddress, tBytes);
    }
    else
    {
        const Iterator_1400845E0 itFound = tPlayers.Find(reinterpret_cast<const Key_1400845E0&>(tRequest.tTo));
        const Player* const pPlayer = static_cast<const Player*>(itFound.node);
        if (pPlayer)
            Send1(pPlayer->tAddress, tBytes);
    }
}
