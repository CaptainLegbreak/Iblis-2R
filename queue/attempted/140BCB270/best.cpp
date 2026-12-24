#include <string.h>

struct Lock_140BC8ED0;
struct Guard_140BC8ED0;
bool sub_0000000140BC8ED0(Guard_140BC8ED0* p, Lock_140BC8ED0* q);   // 0x0000000140BC8ED0

struct UnknownFields_140BCB270
{
    void* pFields;                          // 0x00

    UnknownFields_140BCB270() : pFields(nullptr) {}
    ~UnknownFields_140BCB270();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Message_00000001410F2100;
struct MessageVTable_140BCB270
{
    void* apSlots[3];
    void (*pfnClear)(Message_00000001410F2100* pThis);   // 0x18
};

// A generated protobuf message: three numbers.
struct Message_00000001410F2100
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140BCB270 tUnknown;       // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18

    __forceinline Message_00000001410F2100() : pVtbl(g_00000001416DE220) { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    __forceinline ~Message_00000001410F2100() { pVtbl = g_00000001416DE220; }
    void set_id(unsigned int n) { aHasBits[0] |= 1; aFields[0] = n; }
    void set_kind(unsigned int n) { aHasBits[0] |= 2; aFields[1] = n; }
    void set_limit(unsigned int n) { aHasBits[0] |= 4; aFields[2] = n; }
    void Clear() { static_cast<const MessageVTable_140BCB270*>(pVtbl)->pfnClear(this); }
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
    __forceinline Message_00000001410F2100& operator=(const Message_00000001410F2100& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(from);
        }
        return *this;
    }
};

struct Array_140BD5D30
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08
};
struct Store_140BCB270;
extern void* g_00000001416A2958[];   // 0x00000001416A2958

struct Compare_140BCB270
{
    Store_140BCB270* pStore;                // 0x00
};
struct Callable_140BCB270
{
    const void* pVtbl;                      // 0x00
    Compare_140BCB270 tCompare;             // 0x08
    __forceinline Callable_140BCB270(const Compare_140BCB270& t) : tCompare(t) { pVtbl = g_00000001416A2958; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140BD5D30
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140BD5D30(const Compare_140BCB270& t) { new ((void*)this) Callable_140BCB270(t); }
    ~Comparator_140BD5D30();
    Comparator_140BD5D30(const Comparator_140BD5D30&);
};
bool sub_0000000140BD5D30(Array_140BD5D30* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140BD5D30 compare);   // 0x0000000140BD5D30

struct OptionalKey_140BCB270
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    __forceinline OptionalKey_140BCB270(const OptionalKey_140BCB270& t) : bHasValue(t.bHasValue)
    {
        if (bHasValue)
            nValue = t.nValue;
    }
    bool operator>(const unsigned long long& n) const { return bHasValue ? n < nValue : false; }
    int operator!=(const unsigned long long& n) const { return bHasValue ? n != nValue : 1; }
};
inline int Compare(const unsigned long long& n, const OptionalKey_140BCB270& t)
{
    if (t > n)
        return -1;
    return t != n;
}
struct Entry_140BCB270
{
    unsigned int nId;                       // 0x00
    unsigned int n04;                       // 0x04
    unsigned int nLimit;                    // 0x08
    unsigned int nKind;                     // 0x0C
    char unk0x10[0x38];
    OptionalKey_140BCB270 tKey;             // 0x48
    char unk0x58[0x38];
    bool bUsed;                             // 0x90
    char unk0x91[0x07];
};
struct Request_140BCB270
{
    char unk0x00[0x18];
    unsigned int nId;                       // 0x18
};

struct Store_140BCB270
{
    char unk0x000[0x1E188];
    Entry_140BCB270* pEntries;              // 0x01E188
    unsigned long long nEntries;            // 0x01E190
    char unk0x1E198[0x4FF338 - 0x1E198];
    Array_140BD5D30 tByKey;                 // 0x4FF338

    __forceinline bool IsKey(unsigned long long nEntry, const unsigned long long& nKey) const
    {
        if (!pEntries[nEntry].bUsed || !pEntries[nEntry].tKey.bHasValue)
            return false;
        const OptionalKey_140BCB270 tKey(pEntries[nEntry].tKey);
        return Compare(nKey, tKey) == 0;
    }
    __forceinline bool FindRange(const unsigned long long& nKey, unsigned long long& nFirst, unsigned long long& nLast)
    {
        unsigned long long nWhere;
        void* pFound;
        Compare_140BCB270 tCompare = { this };
        if (!sub_0000000140BD5D30(&tByKey, (void*)&nKey, nWhere, pFound, tCompare))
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
    bool sub_0000000140BCB270(const Request_140BCB270* pRequest, Message_00000001410F2100* pResult, Guard_140BC8ED0* pGuard);
};

// Finds the entry of kind 'OSI' among those filed under the request's id, under the caller's lock, and gives its key message.
// 0x0000000140BCB270
bool Store_140BCB270::sub_0000000140BCB270(const Request_140BCB270* pRequest, Message_00000001410F2100* pResult, Guard_140BC8ED0* pGuard)
{
    sub_0000000140BC8ED0(pGuard, (Lock_140BC8ED0*)this);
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
            const Entry_140BCB270* pEntry = &pEntries[nEntry];
            if (!pEntry->bUsed)
                break;
            if (pEntry->nKind == 0x4F5349)
            {
                Message_00000001410F2100 tKey;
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
