#include <string.h>

struct Lock_140C44300;
struct Guard_140C44300;
bool sub_0000000140C44300(Guard_140C44300* p, Lock_140C44300* q);   // 0x0000000140C44300

struct UnknownFields_140C466A0
{
    void* pFields;                          // 0x00

    UnknownFields_140C466A0() : pFields(nullptr) {}
    ~UnknownFields_140C466A0();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Message_00000001411765B0;
struct MessageVTable_140C466A0
{
    void* apSlots[3];
    void (*pfnClear)(Message_00000001411765B0* pThis);   // 0x18
};

// A generated protobuf message: three numbers.
struct Message_00000001411765B0
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C466A0 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18

    __forceinline Message_00000001411765B0() : pVtbl(g_00000001417CBF80) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_00000001411765B0() { pVtbl = g_00000001417CBF80; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; aFields[0] = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; aFields[1] = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; aFields[2] = n; }
    void Clear() { static_cast<const MessageVTable_140C466A0*>(pVtbl)->pfnClear(this); }
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
    __forceinline Message_00000001411765B0& operator=(const Message_00000001411765B0& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Array_140C51170
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
};
struct Store_140C466A0;
extern void* g_000000014178FE68[];   // 0x000000014178FE68

struct Compare_140C466A0
{
    Store_140C466A0* pStore;                // 0x00
};
struct Callable_140C466A0
{
    const void* pVtbl;                      // 0x00
    Compare_140C466A0 tCompare;             // 0x08
    __forceinline Callable_140C466A0(const Compare_140C466A0& t) : tCompare(t) { pVtbl = g_000000014178FE68; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Compare_140C466A0& t) { new ((void*)this) Callable_140C466A0(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

struct OptionalKey_140C466A0
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    __forceinline OptionalKey_140C466A0(const OptionalKey_140C466A0& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            nValue = t.nValue;
    }
    bool operator>(const unsigned long long& n) const { return bHasValue ? n < nValue : false; }
    int operator!=(const unsigned long long& n) const { return bHasValue ? n != nValue : 1; }
};
inline int Compare(const unsigned long long& n, const OptionalKey_140C466A0& t)
{
    if (t > n)
        return -1;
    return t != n;
}
struct Entry_140C466A0
{
    unsigned int nId;                       // 0x00
    unsigned int n04;                       // 0x04
    unsigned int nLimit;                    // 0x08
    unsigned int nKind;                     // 0x0C
    char unk0x10[0x38];
    OptionalKey_140C466A0 tKey;             // 0x48
    char unk0x58[0x38];
    bool bUsed;                             // 0x90
    char unk0x91[0x07];
};
struct Request_140C466A0
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140C466A0
{
    char unk0x000[0x1E188];
    Entry_140C466A0* pEntries;              // 0x01E188
    unsigned long long nEntries;            // 0x01E190
    char unk0x1E198[0x4FF338 - 0x1E198];
    Array_140C51170 tByKey;                 // 0x4FF338

    __forceinline bool IsKey(unsigned long long nEntry, const unsigned long long& nKey) const
    {
        if (!pEntries[nEntry].bUsed || !pEntries[nEntry].tKey.bHasValue)
            return false;
        const OptionalKey_140C466A0 tKey(pEntries[nEntry].tKey);
        return Compare(nKey, tKey) == 0;
    }
    __forceinline bool FindRange(const unsigned long long& nKey, unsigned long long& nFirst, unsigned long long& nLast)
    {
        unsigned long long nWhere;
        void* pFound;
        Compare_140C466A0 tCompare = { this };
        if (!sub_0000000140C51170(&tByKey, (void*)&nKey, nWhere, pFound, tCompare))
            return false;
        nFirst = nWhere;
        nLast = nWhere;
        for (unsigned long long i = nWhere + 1; i < tByKey.nSize; ++i)
        {
            if (!IsKey(tByKey.pData[i], nKey))
                break;
            ++nLast;
        }
        return true;
    }
    bool sub_0000000140C466A0(const Request_140C466A0* pRequest, Message_00000001411765B0* pResult, Guard_140C44300* pGuard);
};

// Finds the entry of kind 'OSI' among those filed under the request's id, under the caller's lock, and gives its key message.
// 0x0000000140C466A0
bool Store_140C466A0::sub_0000000140C466A0(const Request_140C466A0* pRequest, Message_00000001411765B0* pResult, Guard_140C44300* pGuard)
{
    sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
    unsigned long long nKey = pRequest->nId;
    unsigned long long nFirst;
    unsigned long long nLast;
    if (FindRange(nKey, nFirst, nLast))
    {
        for (unsigned long long i = nFirst; i <= nLast; ++i)
        {
            if (i >= tByKey.nSize)
                break;
            const unsigned long long nEntry = tByKey.pData[i];
            if (nEntry > nEntries)
                break;
            const Entry_140C466A0* pEntry = &pEntries[nEntry];
            if (!pEntry->bUsed)
                break;
            if (pEntry->nKind == 0x4F5349)
            {
                Message_00000001411765B0 tKey;
                tKey.set_id(pEntry->nId);
                tKey.set_limit(pEntry->nLimit);
                tKey.set_kind(0x4F5349);
                *pResult = tKey;
                return true;
            }
        }
    }
    return false;
}
