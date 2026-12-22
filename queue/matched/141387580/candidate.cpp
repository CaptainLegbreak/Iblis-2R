// Sends a named request for an entry: builds the message from the name and the session's own string, and sends it with
// an empty callback under the entry's text; reports not ready (13) or an unknown entry (7) instead.
extern const char g_00000001415F6C40[];     // 0x00000001415F6C40
extern const char g_000000014180A0A8[];     // 0x0000000141800ED8

// A callable slot: 1 alone is empty.
struct IPayload_14008F8C0 { virtual void Destroy(int nFlags); };
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline Payload_1413832F0() : nValue(1) {}
    __forceinline ~Payload_1413832F0()
    {
        IPayload_14008F8C0* pObject = (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Text_1414254D0;
struct Client_1413B4CD0
{
    void sub_00000001414254D0(void* pTarget, Payload_1413832F0& tHandler, const Text_1414254D0* pText);   // 0x00000001414254D0
};

struct Message_14136DF90;
struct Message_140C32A00;
struct Message_141426780;
struct ProtoString_1413B9650;
struct D2Message141426720Strc;
void* sub_0000000141426720(D2Message141426720Strc* pObject);   // 0x0000000141426720
void sub_0000000141426780(Message_141426780* pMessage);   // 0x0000000141426780
void sub_000000014136DF90(Message_14136DF90* pMessage, const char* szKey);   // 0x000000014136DF90
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00

struct Message_141387580
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x48];                    // 0x08

    __forceinline Message_141387580()
    {
        sub_0000000141426720((D2Message141426720Strc*)this);
        pVtbl = g_000000014180A0A8;
    }
    __forceinline ~Message_141387580() { sub_0000000141426780((Message_141426780*)this); }
};

struct ILock_141387580
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_141387580
{
    ILock_141387580* pLock;
    __forceinline Guard_141387580(ILock_141387580* p) : pLock(p) { pLock->Lock(false); }
    __forceinline ~Guard_141387580() { pLock->Unlock(); }
};
struct ErrorSink_141387580
{
    virtual void Slot0();
    virtual void Report(unsigned long long nCode, const void* pText);
};

struct Entry_141387580
{
    char p00[0x38];
    char tName[8];                          // 0x38
};
struct Node_141387580
{
    Node_141387580* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Entry_141387580* pEntry;                // 0x10
};
struct Session_141387580
{
    char p00[0x20];
    char tName[8];                          // 0x20
};
inline unsigned long long HashKey_141387580(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xff51afd7ed558ccdULL;
    nKey ^= nKey >> 33;
    nKey *= 0xc4ceb9fe1a85ec53ULL;
    nKey ^= nKey >> 33;
    return nKey;
}

struct Service_141387580
{
    char p000[0x28];
    Client_1413B4CD0 tClient;               // 0x28
    char p029[0x17];
    ILock_141387580* pLock;                 // 0x40
    char p048[8];
    Session_141387580* pSession;            // 0x50
    ErrorSink_141387580 tErrors;            // 0x58
    char p060[0x28];
    bool bReady;                            // 0x88
    char p089[0xAF];
    unsigned long long nBucketCount;        // 0x138
    Node_141387580** ppBuckets;             // 0x140

    Node_141387580* Find(unsigned long long nKey)
    {
        if (!ppBuckets)
            return nullptr;
        Node_141387580** ppLink = &ppBuckets[HashKey_141387580(nKey) & (nBucketCount - 1)];
        for (Node_141387580* pNode = *ppLink; pNode; pNode = pNode->pNext)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        return *ppLink;
    }
    void sub_0000000141387580(unsigned long long nKey, const char* szName);
};

// 0x0000000141387580
void Service_141387580::sub_0000000141387580(unsigned long long nKey, const char* szName)
{
    Guard_141387580 tGuard(pLock);
    if (!bReady)
    {
        tErrors.Report(0x50000000Dull, g_00000001415F6C40);
        return;
    }
    Node_141387580* pNode = Find(nKey);
    if (!pNode)
    {
        tErrors.Report(0x500000007ull, g_00000001415F6C40);
        return;
    }
    Message_141387580 tMessage;
    sub_000000014136DF90((Message_14136DF90*)&tMessage, szName);
    sub_0000000140C32A00((Message_140C32A00*)&tMessage, (const ProtoString_1413B9650*)pSession->tName);
    tClient.sub_00000001414254D0(&tMessage, Payload_1413832F0(), (const Text_1414254D0*)pNode->pEntry->tName);
}
