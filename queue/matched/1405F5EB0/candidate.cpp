typedef unsigned long long uint64_t;
extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)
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

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_140C2E2D0
{
    Node_140C2E2D0* pNext;                  // 0x00
    String_140C2E2D0 tKey;                  // 0x08
};
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A name in the global registry: the next link and its owned key.
struct Node_1405F5EB0
{
    Node_1405F5EB0* pNext;                  // 0x00
    char* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
    long long nCapacity;                    // 0x18  negative: the key uses its own buffer
};

extern unsigned long long g_00000001419995B8;   // 0x00000001419995B8
extern Node_1405F5EB0** g_00000001419995C0;   // 0x00000001419995C0
extern unsigned long long g_00000001419995C8;   // 0x00000001419995C8
extern const char g_0000000141651500[];   // 0x0000000141651500

struct Object_1405F5EB0
{
    const void* pVtbl;                      // 0x00
    const char* pName;                      // 0x08

    void sub_00000001405F5EB0();
};

// Destructor body: takes the object's name out of the global name registry.
// 0x00000001405F5EB0
void Object_1405F5EB0::sub_00000001405F5EB0()
{
    pVtbl = g_0000000141651500;
    const char* pText = pName;
    unsigned long long nLength = *pText ? strlen(pText) : 0;
    String_1400357E0 tKey;
    sub_000000014005CDB0(&tKey, pText, nLength);
    if (Node_1405F5EB0** ppBuckets = g_00000001419995C0)
    {
        unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        Node_1405F5EB0** ppLink = (Node_1405F5EB0**)sub_0000000140064A60(
            (g_00000001419995B8 - 1) & nHash, (Node_140C2E2D0**)&ppBuckets[(g_00000001419995B8 - 1) & nHash],
            (const String_140C2E2D0*)&tKey);
        if (Node_1405F5EB0* pNode = *ppLink)
        {
            Node_1405F5EB0* pNext = pNode->pNext;
            if (pNode->nCapacity >= 0)
            {
                void* p = pNode->pData;
                sub_0000000140B3AC60()->Free(p);
            }
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --g_00000001419995C8;
        }
    }
    if (!(tKey.nCapacity & 0x8000000000000000ull))
    {
        void* p = tKey.pData;
        sub_0000000140B3AC60()->Free(p);
    }
}
