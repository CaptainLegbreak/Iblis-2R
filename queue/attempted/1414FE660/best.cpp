extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    ProtoString_1413B9650()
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

struct RefCount_1414FE660
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();             // 0x10
    virtual void DeleteThis();          // 0x18
    volatile long nUses;                // 0x08
    volatile long nWeaks;               // 0x0C
};

struct Shared_1414FE660
{
    void* p;
    RefCount_1414FE660* pRep;

    ~Shared_1414FE660()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1414FE660* pRefCount = pRep;
            pRefCount->Destroy();
            long nOld = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
            if (nOld - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Message_140C32B60;
void sub_0000000140C32B60(Message_140C32B60* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32B60
bool sub_0000000140A7E1B0(void* pMessage, ProtoString_1413B9650* pOutput);   // 0x0000000140A7E1B0

struct Request_1414FE660
{
    char unk0x00[0x30];
    unsigned int nHasBits;                  // 0x30
};

struct Session_1414FE660
{
    char unk0x00[0x80];
    ProtoString_1413B9650 tToken;           // 0x80
    char unk0xA8[0xF0 - 0xA8];
    Request_1414FE660* pRequest;            // 0xF0

    Shared_1414FE660 Refresh();             // 0x00000001414FDFA0
    ProtoString_1413B9650 Serialize();
};

// Refreshes the session, fills in the request's token when it has none, and returns the request serialized (empty
// when serializing fails).
// 0x00000001414FE660
ProtoString_1413B9650 Session_1414FE660::Serialize()
{
    Refresh();
    if (!((pRequest->nHasBits >> 3) & 1))
        sub_0000000140C32B60((Message_140C32B60*)pRequest, &tToken);
    ProtoString_1413B9650 tResult;
    if (!sub_0000000140A7E1B0(pRequest, &tResult))
        tResult.clear();
    return tResult;
}
