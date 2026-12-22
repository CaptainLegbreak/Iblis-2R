#include <new>

extern const char g_00000001417CE890[];   // 0x00000001417CE890
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// A repeated field's storage: data, count and capacity.
struct Repeated_141127340
{
    void* pData;
    unsigned long long nCount;

    Repeated_141127340() : pData(nullptr), nCount(0) {}
};

// A generated protobuf message, 0x68 bytes.
struct Message_141127340
{
    const void* pVtbl;                         // 0x00
    void* pMetadata;                           // 0x08
    unsigned int aHasBits[1];                  // 0x10
    int nCachedSize;                           // 0x14
    unsigned long long n18;                    // 0x18
    ProtoString_1413B9650* p20;                // 0x20
    ProtoString_1413B9650* p28;                // 0x28
    Repeated_141127340 tFirst;                 // 0x30
    unsigned long long n40;                    // 0x40
    Repeated_141127340 tSecond;                // 0x48
    int n58;                                   // 0x58
    unsigned long long n60;                    // 0x60

    Message_141127340()
        : pVtbl(g_00000001417CE890), pMetadata(nullptr), tFirst(), tSecond(), n58(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p28 = pEmpty;
        p20 = pEmpty;
        n60 = 0;
        n18 = 0;
    }
    void MergeFrom(const Message_141127340& from);   // 0x00000001411A0340
};

// An array of messages; the top bit of the capacity marks storage it does not own.
struct MessageArray_141127340
{
    Message_141127340* pData;                  // 0x00
    unsigned long long nCount;                 // 0x08
    unsigned long long nCapacity : 63;         // 0x10
    unsigned long long bBorrowed : 1;

    void Reserve(unsigned long long nMinimum);   // 0x0000000141127440
    void Add(const Message_141127340& tValue);
};

// Appends a copy of the message; a message that lives in this array is found again after the storage grows.
// 0x0000000141127340
void MessageArray_141127340::Add(const Message_141127340& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        Reserve(nCount + 1);
    Message_141127340* p = new (pData + nCount) Message_141127340();
    p->MergeFrom(nIndex < nCount ? pData[nIndex] : tValue);
    ++nCount;
}
