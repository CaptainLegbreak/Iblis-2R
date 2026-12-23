struct Lock_1413939F0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1413939F0
{
    Lock_1413939F0* p;

    Guard_1413939F0(Lock_1413939F0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1413939F0() { p->Leave(); }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Object_141387170;
Object_141387170* sub_0000000141387170(Object_141387170* pThis, Object_141387170* pFrom);   // 0x0000000141387170
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
struct Table_1413939F0
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_1413939F0() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct State_1413939F0
{
    int nId;                                // 0x00
    String_140035890 tName;                 // 0x08
    struct First : Table_1413939F0 { ~First() { Member_140079D20(reinterpret_cast<D2BucketTable*>(this)); } } tFirst; // 0x30
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    struct Second : Table_1413939F0 { ~Second() { sub_0000000140095510(reinterpret_cast<Map_140095510*>(this)); } } tSecond; // 0x58

    State_1413939F0() : nId(0), b50(false), b51(false) {}
    State_1413939F0& operator=(State_1413939F0&& t)
    {
        sub_0000000141387170(reinterpret_cast<Object_141387170*>(this), reinterpret_cast<Object_141387170*>(&t));
        return *this;
    }
};
struct Timers_1413939F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Peer_1413939F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Close();
};
struct Events_1413939F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnStopped();
};
struct Node_1413939F0
{
    Node_1413939F0* pNext;                 // 0x00
    Peer_1413939F0* pPeer;                 // 0x08
};
struct Iterator_1413939F0
{
    Node_1413939F0* pNode;                 // 0x00
    Node_1413939F0** ppBucket;             // 0x08
    Node_1413939F0** ppEnd;                // 0x10

    void SkipEmpty()
    {
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        SkipEmpty();
    }
};
struct Peers_1413939F0
{
    unsigned long long nBuckets;            // 0x00
    Node_1413939F0** ppBuckets;            // 0x08

    Iterator_1413939F0 begin() const
    {
        Iterator_1413939F0 t;
        if (ppBuckets)
        {
            t.pNode = *ppBuckets;
            t.ppBucket = ppBuckets;
            t.ppEnd = ppBuckets + nBuckets;
            t.SkipEmpty();
        }
        else
        {
            t.pNode = nullptr;
            t.ppBucket = nullptr;
            t.ppEnd = nullptr;
        }
        return t;
    }
};
struct Text_1413939F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
struct Session_1413939F0
{
    char unk0x000[0x10];
    Lock_1413939F0* pLock;                 // 0x010
    Timers_1413939F0* pTimers;             // 0x018
    char unk0x020[0x28];
    Text_1413939F0 tText;                  // 0x048
    char unk0x058[0x18];
    Events_1413939F0 tEvents;              // 0x070
    char unk0x078[0x28];
    State_1413939F0 tState;                // 0x0A0
    bool bRunning;                          // 0x118
    unsigned long long nTimer;              // 0x120
    char unk0x128[0x10];
    Peers_1413939F0 tPeers;                // 0x138
};

// Stops the session: cancels its timer, clears its state, closes every peer, and says so when it ran.
// 0x00000001413939F0
void sub_00000001413939F0(Session_1413939F0* pSession)
{
    Guard_1413939F0 tGuard(pSession->pLock);
    pSession->pTimers->Cancel(pSession->nTimer);
    const bool bRan = pSession->bRunning;
    pSession->bRunning = false;
    pSession->tState = State_1413939F0();
    pSession->tText.clear();
    for (Iterator_1413939F0 it = pSession->tPeers.begin(); it.pNode; it.Next())
        it.pNode->pPeer->Close();
    if (bRan)
        pSession->tEvents.OnStopped();
}
