extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    ProtoString_14132B2C0()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = '\0';
    }

    void clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

struct RefCount_141470030
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();             // 0x10
    virtual void DeleteThis();          // 0x18
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

struct Shared_141470030
{
    void* p;
    RefCount_141470030* pRep;

    ~Shared_141470030()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_141470030* pRefCount = pRep;
            pRefCount->Destroy();
            long nOld = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nOld - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Message_140BB7BF0;
void sub_0000000140BB7BF0(Message_140BB7BF0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7BF0
bool sub_0000000140A04420(void* pMessage, ProtoString_14132B2C0* pOutput);   // 0x0000000140A04420

struct Request_141470030
{
    char unk0x00[0x30];
    unsigned int nHasBits;                  // 0x30
};

struct Session_141470030
{
    char unk0x00[0x80];
    ProtoString_14132B2C0 tToken;           // 0x80
    char unk0xA8[0xF0 - 0xA8];
    Request_141470030* pRequest;            // 0xF0

    Shared_141470030 Refresh();             // 0x000000014146F970
    ProtoString_14132B2C0 Serialize();
};

// Refreshes the session, fills in the request's token when it has none, and returns the request serialized (empty
// when serializing fails).
// 0x0000000141470030
ProtoString_14132B2C0 Session_141470030::Serialize()
{
    Refresh();
    if (!((pRequest->nHasBits >> 3) & 1))
        sub_0000000140BB7BF0((Message_140BB7BF0*)pRequest, &tToken);
    ProtoString_14132B2C0 tResult;
    if (!sub_0000000140A04420(pRequest, &tResult))
        tResult.clear();
    return tResult;
}
