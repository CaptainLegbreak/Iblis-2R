// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};

struct Key_14146A650;
struct Node_14146A650
{
    char a00[0x30];
    const char* pValue;                         // 0x30
    unsigned long long nValue;                  // 0x38
};
struct Iterator_14146A650
{
    Node_14146A650* pNode;                      // 0x00
    void* pBucket;                              // 0x08
    void* pEnd;                                 // 0x10

    Iterator_14146A650(const Iterator_14146A650& t);
};
struct Headers
{
    Iterator_14146A650 Find(const String_1400357E0& tKey);   // 0x000000014146A650
};
struct Response_141471560
{
    char a00[0x58];
    Headers tHeaders;                 // 0x58
};

__forceinline Iterator_14146A650 Find_141471560(Response_141471560& tResponse, const char* sz)
{
    const String_1400357E0 tKey(sz, 4);
    return tResponse.tHeaders.Find(tKey);
}
__forceinline String_1400357E0 Copy(const String_1400357E0& t) { return String_1400357E0(t.pData, t.nSize); }
// The value of the reply's Etag header, or an empty text.
// 0x0000000141471560
String_1400357E0 sub_0000000141471560(Response_141471560& tResponse)
{
    {
        const Iterator_14146A650 it(Find_141471560(tResponse, "Etag"));
        if (it.pNode)
        {
            const String_1400357E0 tValue(it.pNode->pValue, it.pNode->nValue);
            return Copy(tValue);
        }
    }
    {
        const String_1400357E0 tNone;
        return Copy(tNone);
    }
}
