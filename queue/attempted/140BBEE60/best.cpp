#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_000000014171A1A8[];   // 0x000000014171A1A8
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
void sub_00000001406A3620();   // 0x00000001406A3620
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_140BBECC0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_140BBECC0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

// A generated protobuf (2.x) message, 0x48 bytes.
struct Message_0000000141344FE0
{
    const void* pVtbl;                         // 0x00
    LiteString_140BBECC0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    ProtoString_14132B2C0* p38;
    unsigned int n40;
    unsigned char pad44[0x4];

    // The copy constructor: a default message, then everything merged in from the source.
    Message_0000000141344FE0(const Message_0000000141344FE0& from)
        : pVtbl(g_000000014171A1A8)
    {
        sub_00000001406A3620();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        n40 = 0;
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141344FE0& from);   // 0x0000000141344FE0
    void Destroy()
    {
        (*(void (**)(Message_0000000141344FE0*, int))pVtbl)(this, 0);
    }
};


// An array of messages; the top bit of the capacity marks storage it does not own.
struct MessageArray_140BBECC0
{
    Message_0000000141344FE0* pData;           // 0x00
    unsigned long long nCount;                 // 0x08
    unsigned long long nCapacity : 63;         // 0x10
    unsigned long long bBorrowed : 1;

    MessageArray_140BBECC0(MessageArray_140BBECC0&& tOther);
};

// Move constructor: takes over the other array's storage when it owns it, else copies its messages into new storage.
// 0x0000000140BBEE60
MessageArray_140BBECC0::MessageArray_140BBECC0(MessageArray_140BBECC0&& tOther)
    : pData(nullptr), nCount(0), nCapacity(0), bBorrowed(0)
{
    Message_0000000141344FE0* pFirst = tOther.pData;
    if (!tOther.bBorrowed)
    {
        pData = pFirst;
        nCount = tOther.nCount;
        nCapacity = tOther.nCapacity;
        bBorrowed = 0;
        tOther.nCapacity = 0;
        tOther.pData = nullptr;
        tOther.nCount = 0;
    }
    else
    {
        Message_0000000141344FE0* pLast = pFirst + tOther.nCount;
        unsigned long long n = pLast - pFirst;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        Message_0000000141344FE0* pTo = (Message_0000000141344FE0*)pfnAlloc(pAllocator, n * sizeof(Message_0000000141344FE0), 16);
        pData = pTo;
        nCapacity = n;
        bBorrowed = 0;
        for (unsigned long long i = 0; pFirst + i != pLast; ++i)
            new (&pTo[i]) Message_0000000141344FE0(pFirst[i]);
        nCount = n;
    }
}
