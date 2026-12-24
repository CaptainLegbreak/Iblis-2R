struct Lock_141304B70
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141304B70
{
    Lock_141304B70* p;

    Guard_141304B70(Lock_141304B70* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141304B70() { p->Leave(); }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Object_1412F84F0;
Object_1412F84F0* sub_00000001412F84F0(Object_1412F84F0* pThis, Object_1412F84F0* pFrom);   // 0x00000001412F84F0
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct Table_141304B70
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Table_141304B70() { nBuckets = 8; nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct State_141304B70
{
    int nId;                                // 0x00
    String_1400357E0 tName;                 // 0x08
    struct First : Table_141304B70 { ~First() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); } } tFirst; // 0x30
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    struct Second : Table_141304B70 { ~Second() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); } } tSecond; // 0x58

    State_141304B70() : nId(0), b50(false), b51(false) {}
    State_141304B70& operator=(State_141304B70&& t)
    {
        sub_00000001412F84F0(reinterpret_cast<Object_1412F84F0*>(this), reinterpret_cast<Object_1412F84F0*>(&t));
        return *this;
    }
};
struct Timers_141304B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Cancel(unsigned long long nTimer);
};
struct Peer_141304B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Close();
};
struct Events_141304B70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnStopped();
};
struct Node_141304B70
{
    Node_141304B70* pNext;                 // 0x00
    Peer_141304B70* pPeer;                 // 0x08
};
struct Iterator_141304B70
{
    Node_141304B70* pNode;                 // 0x00
    Node_141304B70** ppBucket;             // 0x08
    Node_141304B70** ppEnd;                // 0x10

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
struct Peers_141304B70
{
    unsigned long long nBuckets;            // 0x00
    Node_141304B70** ppBuckets;            // 0x08

    Iterator_141304B70 begin() const
    {
        Iterator_141304B70 t;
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
struct Text_141304B70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
struct Session_141304B70
{
    char unk0x000[0x10];
    Lock_141304B70* pLock;                 // 0x010
    Timers_141304B70* pTimers;             // 0x018
    char unk0x020[0x28];
    Text_141304B70 tText;                  // 0x048
    char unk0x058[0x18];
    Events_141304B70 tEvents;              // 0x070
    char unk0x078[0x30];
    State_141304B70 tState;                // 0x0A0
    bool bRunning;                          // 0x118
    unsigned long long nTimer;              // 0x120
    char unk0x128[0x10];
    Peers_141304B70 tPeers;                // 0x138
};

// Stops the session: cancels its timer, clears its state, closes every peer, and says so when it ran.
// 0x0000000141304B70
void sub_0000000141304B70(Session_141304B70* pSession)
{
    Guard_141304B70 tGuard(pSession->pLock);
    pSession->pTimers->Cancel(pSession->nTimer);
    const bool bRan = pSession->bRunning;
    pSession->bRunning = false;
    pSession->tState = State_141304B70();
    pSession->tText.clear();
    for (Iterator_141304B70 it = pSession->tPeers.begin(); it.pNode; it.Next())
        it.pNode->pPeer->Close();
    if (bRan)
        pSession->tEvents.OnStopped();
}
