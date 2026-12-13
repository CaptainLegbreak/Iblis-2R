struct sub_0000000140BBF320_Guid
{
    unsigned long long nLow;    // +0x00
    unsigned long long nHigh;   // +0x08
};

extern const sub_0000000140BBF320_Guid g_0000000141788DC0;   // 0x0000000141788DC0

extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

inline bool sub_0000000140BBF320_IsEqualGuid(const sub_0000000140BBF320_Guid& tLeft, const sub_0000000140BBF320_Guid& tRight)
{
    return !memcmp(&tLeft, &tRight, sizeof(sub_0000000140BBF320_Guid));
}

struct sub_0000000140BBF320_Unknown
{
    virtual long QueryInterface(const sub_0000000140BBF320_Guid& tIid, void** ppObject);
};

struct sub_0000000140BBF320_Object
{
    void* pVTable;                              // +0x00
    sub_0000000140BBF320_Unknown* pOuter;       // +0x08
    char unk0x10[0x08];                         // +0x10
    volatile long nRefCount;                    // +0x18

    long QueryInterface(const sub_0000000140BBF320_Guid& tIid, void** ppObject);
};

extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// 0x0000000140BBF320
long sub_0000000140BBF320_Object::QueryInterface(const sub_0000000140BBF320_Guid& tIid, void** ppObject)
{
    if (sub_0000000140BBF320_IsEqualGuid(tIid, g_0000000141788DC0))
    {
        *ppObject = this;
        _InterlockedExchangeAdd(&nRefCount, 1);
        return 0;
    }
    return pOuter->QueryInterface(tIid, ppObject);
}
