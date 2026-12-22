typedef unsigned long long uint64_t;
extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_140CA9E50
{
    Node_140CA9E50* pNext;                  // 0x00
    String_140CA9E50 tKey;                  // 0x08
};
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A name in the global registry: the next link and its owned key.
struct Node_1406657F0
{
    Node_1406657F0* pNext;                  // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18  negative: the key uses its own buffer
};

extern unsigned long long g_0000000141A88790;   // 0x0000000141A88790
extern Node_1406657F0** g_0000000141A88798;   // 0x0000000141A88798
extern unsigned long long g_0000000141A887A0;   // 0x0000000141A887A0
extern const char g_000000014173E188[];   // 0x000000014173E188

struct Object_1406657F0
{
    const void* pVtbl;                      // 0x00
    const char* pName;                      // 0x08

    void sub_00000001406657F0();
};

// Destructor body: takes the object's name out of the global name registry.
// 0x00000001406657F0
void Object_1406657F0::sub_00000001406657F0()
{
    pVtbl = g_000000014173E188;
    const char* pText = pName;
    unsigned long long nLength = *pText ? strlen(pText) : 0;
    String_140035890 tKey;
    sub_000000014005CDA0(&tKey, pText, nLength);
    if (Node_1406657F0** ppBuckets = g_0000000141A88798)
    {
        unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
        Node_1406657F0** ppLink = (Node_1406657F0**)sub_0000000140069FB0(
            (g_0000000141A88790 - 1) & nHash, (Node_140CA9E50**)&ppBuckets[(g_0000000141A88790 - 1) & nHash],
            (const String_140CA9E50*)&tKey);
        if (Node_1406657F0* pNode = *ppLink)
        {
            Node_1406657F0* pNext = pNode->pNext;
            if (pNode->nCapacity >= 0)
            {
                void* p = pNode->pData;
                sub_0000000140BB4BD0()->Free(p);
            }
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --g_0000000141A887A0;
        }
    }
    if (!(tKey.nCapacity & 0x8000000000000000ull))
    {
        void* p = tKey.pData;
        sub_0000000140BB4BD0()->Free(p);
    }
}
