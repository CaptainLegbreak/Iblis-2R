// Sends a named request for an entry: builds the message from the name and the session's own string, and sends it with
// an empty callback under the entry's text; reports not ready (13) or an unknown entry (7) instead.
extern const char g_0000000141713DA8[];     // 0x0000000141713DA8

// A callable slot: 1 alone is empty.
struct IPayload_14007FF80 { virtual void Destroy(int nFlags); };
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Payload_1412F4B00() : nValue(1) {}
    __forceinline ~Payload_1412F4B00()
    {
        IPayload_14007FF80* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Text_1413966B0;
struct Client_141326950
{
    void sub_00000001413966B0(void* pTarget, Payload_1412F4B00& tHandler, const Text_1413966B0* pText);   // 0x00000001413966B0
};

struct Object_14148D950;
struct Message_140BB7A90;
struct Message_141397950;
struct ProtoString_14132B2C0;
struct D2Message141426720Strc;
void* sub_00000001413978F0(D2Message141426720Strc* pObject);   // 0x00000001413978F0
void sub_0000000141397950(Message_141397950* pMessage);   // 0x0000000141397950
void sub_00000001412D5900(Object_14148D950* pThis, const char* pValue);   // 0x00000001412D5900
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90

struct Message_1412F8900
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x48];                    // 0x08

    __forceinline Message_1412F8900()
    {
        sub_00000001413978F0((D2Message141426720Strc*)this);
        pVtbl = g_0000000141713DA8;
    }
    __forceinline ~Message_1412F8900() { sub_0000000141397950((Message_141397950*)this); }
};

struct ILock_1412F8900
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412F8900
{
    ILock_1412F8900* pLock;
    __forceinline Guard_1412F8900(ILock_1412F8900* p) : pLock(p) { pLock->Lock(false); }
    __forceinline ~Guard_1412F8900() { pLock->Unlock(); }
};
struct ErrorSink_1412F8900
{
    virtual void Slot0();
    virtual void Report(unsigned long long nCode, const void* pText);
};

struct Entry_1412F8900
{
    char p00[0x38];
    char tName[8];                          // 0x38
};
struct Node_1412F8900
{
    Node_1412F8900* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Entry_1412F8900* pEntry;                // 0x10
};
struct Session_1412F8900
{
    char p00[0x20];
    char tName[8];                          // 0x20
};
inline unsigned long long HashKey_1412F8900(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xff51afd7ed558ccdULL;
    nKey ^= nKey >> 33;
    nKey *= 0xc4ceb9fe1a85ec53ULL;
    nKey ^= nKey >> 33;
    return nKey;
}

struct Service_1412F8900
{
    char p000[0x28];
    Client_141326950 tClient;               // 0x28
    char p029[0x17];
    ILock_1412F8900* pLock;                 // 0x40
    char p048[8];
    Session_1412F8900* pSession;            // 0x50
    ErrorSink_1412F8900 tErrors;            // 0x58
    char p060[0x30];
    bool bReady;                            // 0x90
    char p089[0xAF];
    unsigned long long nBucketCount;        // 0x140
    Node_1412F8900** ppBuckets;             // 0x148

    Node_1412F8900* Find(unsigned long long nKey)
    {
        if (!ppBuckets)
            return nullptr;
        Node_1412F8900** ppLink = &ppBuckets[HashKey_1412F8900(nKey) & (nBucketCount - 1)];
        for (Node_1412F8900* pNode = *ppLink; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        return *ppLink;
    }
    void sub_00000001412F8900(unsigned long long nKey, const char* szName);
};

// 0x00000001412F8900
void Service_1412F8900::sub_00000001412F8900(unsigned long long nKey, const char* szName)
{
    Guard_1412F8900 tGuard(pLock);
    if (!bReady)
    {
        tErrors.Report(0x50000000Dull, "[INTERNAL] Not connected");
        return;
    }
    Node_1412F8900* pNode = Find(nKey);
    if (!pNode)
    {
        tErrors.Report(0x500000007ull, "[INTERNAL] Invalid toon");
        return;
    }
    Message_1412F8900 tMessage;
    sub_00000001412D5900((Object_14148D950*)&tMessage, szName);
    sub_0000000140BB7A90((Message_140BB7A90*)&tMessage, (const ProtoString_14132B2C0*)pSession->tName);
    tClient.sub_00000001413966B0(&tMessage, Payload_1412F4B00(), (const Text_1413966B0*)pNode->pEntry->tName);
}
