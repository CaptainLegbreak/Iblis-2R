#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14005CEC0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
};
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

struct String_140CA9E50
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

struct Node_140CA9E50
{
    char _unk00[0x50];
    int nValue;                 // 0x50
};

unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

extern unsigned long long g_00000001419D4C10;   // 0x0000000141A88790
extern Node_140CA9E50** g_00000001419D4C18;     // 0x0000000141A88798

// A string with 48 bytes of storage of its own; the top bit of its capacity is set while it uses them.
struct Text48_1400AB7F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[48];                       // 0x18

        Text48_1400AB7F0(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = '\0';
        const unsigned long long nLength = *pText ? strlen(pText) : 0;
        nCapacity = 0x2F;
        bNotOwned = 1;
        sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = '\0';
        nSize = nLength;
    }
};

static inline Node_140CA9E50* Find_1400AB7F0(const char* pData, unsigned long long nSize, const String_140CA9E50* pKey)
{
    Node_140CA9E50** ppBuckets = g_00000001419D4C18;
    if (!ppBuckets)
        return 0;
    unsigned long long nHash = sub_0000000140064860(pData, nSize);
    return *sub_0000000140069FB0(nHash, &ppBuckets[(g_00000001419D4C10 - 1) & nHash], pKey);
}

// Looks a name up in the global table and returns its value, or 0.
// 0x00000001400AB7F0
int sub_00000001400AB7F0(const char* szName)
{
    Text48_1400AB7F0 tName(szName);
    char* pData = tName.pData;
    Node_140CA9E50* pNode = Find_1400AB7F0(pData, tName.nSize, reinterpret_cast<const String_140CA9E50*>(&tName));
    if (!tName.bNotOwned)
        sub_0000000140BB4BD0()->Free(pData);
    return pNode ? pNode->nValue : 0;
}
