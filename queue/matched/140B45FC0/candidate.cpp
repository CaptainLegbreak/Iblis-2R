struct sub_0000000140B45010_Guid
{
    unsigned long long nLow;    // +0x00
    unsigned long long nHigh;   // +0x08
};

extern const sub_0000000140B45010_Guid g_000000014169BB98;   // 0x000000014169BB98
extern const sub_0000000140B45010_Guid g_000000014169BC60;   // 0x000000014169BC60
extern const sub_0000000140B45010_Guid g_000000014169BC78;   // 0x000000014169BC78
extern const sub_0000000140B45010_Guid g_000000014169BC48;   // 0x000000014169BC48

extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

inline bool IsEqualsub_0000000140B45010_Guid(const sub_0000000140B45010_Guid& tLeft, const sub_0000000140B45010_Guid& tRight)
{
    return !memcmp(&tLeft, &tRight, sizeof(sub_0000000140B45010_Guid));
}

extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140B45F30
{
    void* pVTable;              // +0x00
    volatile long nRefCount;    // +0x08
};

long sub_0000000140B44E90(Object_140B45F30* pThis, void** ppObject);   // 0x0000000140B44E90

// QueryInterface: three interfaces of its own, the base one through the base class.
// 0x0000000140B45FC0
long sub_0000000140B45FC0(Object_140B45F30* pThis, const sub_0000000140B45010_Guid& tIid, void** ppObject)
{
    if (IsEqualsub_0000000140B45010_Guid(tIid, g_000000014169BB98) || IsEqualsub_0000000140B45010_Guid(tIid, g_000000014169BC60)
        || IsEqualsub_0000000140B45010_Guid(tIid, g_000000014169BC78))
    {
        *ppObject = pThis;
        _InterlockedExchangeAdd(&pThis->nRefCount, 1);
        return 0;
    }
    if (IsEqualsub_0000000140B45010_Guid(tIid, g_000000014169BC48))
        return sub_0000000140B44E90(pThis, ppObject);
    *ppObject = nullptr;
    return 0x80004002;
}
