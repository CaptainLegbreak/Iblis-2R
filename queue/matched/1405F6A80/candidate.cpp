#include <cstring>

typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Node_1405F6A80
{
    Node_1405F6A80* pNext;                  // 0x00
    String_1400357E0 tKey;                  // 0x08
    void* pValue;                           // 0x30
};

static __forceinline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)nLeft == (int)nRight ? 0 : 1;
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Map_1405F6A80
{
    unsigned long long nBuckets;            // 0x00
    Node_1405F6A80** ppBuckets;             // 0x08

    __forceinline Node_1405F6A80* Find(const char* pData, const String_1400357E0& tKey)
    {
        Node_1405F6A80** pp = ppBuckets;
        if (!pp)
            return nullptr;
        unsigned long long nSize = tKey.nSize;
        unsigned long long nHash = sub_000000014005F960(pData, nSize);
        // non-original: the barrier and the volatile read keep the hash in its own register, as in the image.
        _ReadWriteBarrier();
        nHash &= (*(unsigned long long volatile*)&nBuckets - 1);
        Node_1405F6A80** ppLink = pp + nHash;
        for (Node_1405F6A80* pNode = *ppLink; pNode; pNode = pNode->pNext)
        {
            if (CompareText(pData, nSize, pNode->tKey.pData, pNode->tKey.nSize) == 0)
                break;
            ppLink = &pNode->pNext;
        }
        return *ppLink;
    }
};

struct Result_1405F6A80
{
    void* pValue;
};

struct Owner_1405F6A80
{
    char unknown0x00[0x28];
    Map_1405F6A80 tMap;                     // 0x28

    Result_1405F6A80* sub_00000001405F6A80(Result_1405F6A80* pResult, const char* szName);
};

// Looks a value up by name; null when there is none.
// 0x00000001405F6A80
Result_1405F6A80* Owner_1405F6A80::sub_00000001405F6A80(Result_1405F6A80* pResult, const char* szName)
{
    pResult->pValue = nullptr;
    String_1400357E0 tKey;
    sub_000000014005CDB0(&tKey, szName, *szName ? strlen(szName) : 0);
    char* pData = tKey.pData;
    Node_1405F6A80* pNode = tMap.Find(pData, tKey);
    if (!(tKey.nCapacity & 0x8000000000000000ull))
        sub_0000000140B3AC60()->Free(pData);
    if (pNode)
        pResult->pValue = pNode->pValue;
    return pResult;
}
