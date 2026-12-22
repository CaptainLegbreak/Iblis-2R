extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// String with a 48-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x30];                     // 0x18

    __forceinline String_140035890(const char* pText);
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

__forceinline String_140035890::String_140035890(const char* pText)
{
    nSize = 0;
    pData = aBuffer;
    nCapacity = 0xF;
    bNotOwned = 1;
    aBuffer[0] = '\0';
    const unsigned long long nLength = *pText ? strlen(pText) : nSize;
    nCapacity = 0x2F;
    bNotOwned = 1;
    sub_000000014005CEC0(this, nLength);
    if (nLength)
        memcpy(pData, pText, nLength);
    pData[nLength] = '\0';
    nSize = nLength;
}

struct String_140CA9E50;

// A named entry in the lookup table; its value sits after the key.
struct Node_140CA9E50
{
    char _unk00[0x50];
    int nValue;                 // 0x50
};

unsigned long long sub_0000000140064860(const char* pData, unsigned long long nSize);   // 0x0000000140064860
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

extern unsigned long long g_00000001419D4C50;   // 0x00000001419D4C50
extern Node_140CA9E50** g_00000001419D4C58;   // 0x00000001419D4C58

__forceinline Node_140CA9E50* FindNode(const char* szName)
{
    Node_140CA9E50* pNode = nullptr;
    String_140035890 tKey(szName);
    Node_140CA9E50** ppBuckets = g_00000001419D4C58;
    char* pKeyData = tKey.pData;
    if (ppBuckets)
    {
        unsigned long long nHash = sub_0000000140064860(pKeyData, tKey.nSize);
        pNode = *sub_0000000140069FB0(nHash, &ppBuckets[(g_00000001419D4C50 - 1) & nHash], (const String_140CA9E50*)&tKey);
    }
    if (!tKey.bNotOwned)
        sub_0000000140BB4BD0()->Free(pKeyData);
    return pNode;
}

// Looks a name up in the global table and returns its value, or 0 when the name is not there.
// 0x00000001400AB940
int sub_00000001400AB940(const char* szName)
{
    Node_140CA9E50* pNode = FindNode(szName);
    { if (pNode) return pNode->nValue; return 0; }
}
