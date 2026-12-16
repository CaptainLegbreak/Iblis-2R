struct sub_0000000140BBF320_Guid
{
    unsigned long long nLow;    // +0x00
    unsigned long long nHigh;   // +0x08
};

extern const sub_0000000140BBF320_Guid g_0000000141788D88;   // 0x0000000141788D88
extern const sub_0000000140BBF320_Guid g_0000000141788E00;   // 0x0000000141788E00
extern const sub_0000000140BBF320_Guid g_0000000141788E18;   // 0x0000000141788E18
extern const sub_0000000140BBF320_Guid g_0000000141788DC0;   // 0x0000000141788DC0

extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

inline bool IsEqualsub_0000000140BBF320_Guid(const sub_0000000140BBF320_Guid& tLeft, const sub_0000000140BBF320_Guid& tRight)
{
    return !memcmp(&tLeft, &tRight, sizeof(sub_0000000140BBF320_Guid));
}

extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140BC0380
{
    void* pVTable;              // +0x00
    volatile long nRefCount;    // +0x08
};

long sub_0000000140BBF1A0(Object_140BC0380* pThis, void** ppObject);   // 0x0000000140BBF1A0

// QueryInterface: three interfaces of its own, the base one through the base class.
// 0x0000000140BC0380
long sub_0000000140BC0380(Object_140BC0380* pThis, const sub_0000000140BBF320_Guid& tIid, void** ppObject)
{
    if (IsEqualsub_0000000140BBF320_Guid(tIid, g_0000000141788D88) || IsEqualsub_0000000140BBF320_Guid(tIid, g_0000000141788E00)
        || IsEqualsub_0000000140BBF320_Guid(tIid, g_0000000141788E18))
    {
        *ppObject = pThis;
        _InterlockedExchangeAdd(&pThis->nRefCount, 1);
        return 0;
    }
    if (IsEqualsub_0000000140BBF320_Guid(tIid, g_0000000141788DC0))
        return sub_0000000140BBF1A0(pThis, ppObject);
    *ppObject = nullptr;
    return 0x80004002;
}
