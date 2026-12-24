#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
};

struct String_140C2E2D0
{
    const char* pData;        // 0x00
    unsigned long long nSize; // 0x08
    long long nCapacity;      // 0x10
};

struct Node_140C2E2D0
{
    char _unk00[0x50];
    int n50; // 0x50
};

unsigned long long sub_000000014005F960(const void* pData, unsigned long long nSize);   // 0x000000014005F960
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey); // 0x0000000140064A60

struct HashTable_14009C5C0
{
    unsigned long long nBuckets; // 0x00
    Node_140C2E2D0** ppBuckets;  // 0x08
};
extern HashTable_14009C5C0 g_00000001418E5C30; // 0x00000001418E5C30

// A string with 48 bytes of storage of its own; the top bit of its capacity is set while it uses them.
struct Text48_14009AA70
{
    char* pData;                       // 0x00
    unsigned long long nSize;          // 0x08
    unsigned long long nCapacity : 63; // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x30]; // 0x18

    // Inlined from 0x0000000140488250.
    Text48_14009AA70(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = '\0';
        const unsigned long long nLength = *pText ? strlen(pText) : 0;
        nCapacity = 0x2F;
        bNotOwned = 1;
        (reinterpret_cast<String_1400357E0*>(this))->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = '\0';
        nSize = nLength;
    }
};

// Looks a name up in the global name table and returns the number at 0x50 of its entry, or 0.
// 0x000000014009AA70
int sub_000000014009AA70(const char* szName)
{
    Node_140C2E2D0* pNode = nullptr;
    {
        Text48_14009AA70 tName(szName);
        Node_140C2E2D0** ppBuckets = g_00000001418E5C30.ppBuckets;
        const String_140C2E2D0* pKey = reinterpret_cast<const String_140C2E2D0*>(&tName);
        const char* pData = pKey->pData;
        if (ppBuckets)
        {
            unsigned long long nHash = sub_000000014005F960(pData, pKey->nSize);
            pNode = *sub_0000000140064A60(nHash, &ppBuckets[nHash & (g_00000001418E5C30.nBuckets - 1)], pKey);
        }
        if (!tName.bNotOwned)
            sub_0000000140B3AC60()->Free((void*)pData);
    }
    if (pNode)
        return pNode->n50;
    return 0;
}
