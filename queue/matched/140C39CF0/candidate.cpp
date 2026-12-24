// Source by chat 2r-pty9 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_0000000141807350[];   // 0x0000000141807350
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// The unknown fields, kept as a string with a 16-byte inline buffer.
struct LiteString_140C39CF0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_140C39CF0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};

// A generated protobuf (2.x) message, 0x48 bytes.
struct Message_00000001413D37B0
{
    const void* pVtbl;                         // 0x00
    LiteString_140C39CF0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    ProtoString_1413B9650* p38;
    unsigned int n40;
    unsigned char pad44[0x4];

    // The copy constructor: a default message, then everything merged in from the source.
    Message_00000001413D37B0(const Message_00000001413D37B0& from)
        : pVtbl(g_0000000141807350)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        p38 = pEmpty;
        n40 = 0;
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001413D37B0& from);   // 0x00000001413D37B0
    void Destroy()
    {
        (*(void (**)(Message_00000001413D37B0*, int))pVtbl)(this, 0);
    }
};


// An array of messages; the top bit of the capacity marks storage it does not own.
struct MessageArray_140C39CF0
{
    Message_00000001413D37B0* pData;           // 0x00
    unsigned long long nCount;                 // 0x08
    unsigned long long nCapacity : 63;         // 0x10
    unsigned long long bBorrowed : 1;
};

// Grows the array to hold at least nMinimum messages (half again as many when that is more), copying them into new
// storage, destroying the old ones and freeing the old storage when it was owned.
// 0x0000000140C39CF0
void sub_0000000140C39CF0(MessageArray_140C39CF0* pArray, unsigned long long nMinimum)
{
    if (nMinimum <= pArray->nCapacity)
        return;
    unsigned long long nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
    if (nNew < nMinimum)
        nNew = nMinimum;
    pArray->nCapacity = nNew;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    Message_00000001413D37B0* pNewData = (Message_00000001413D37B0*)pfnAlloc(pAllocator, nNew * sizeof(Message_00000001413D37B0), 16);
    Message_00000001413D37B0* pTo = pNewData;
    Message_00000001413D37B0* pLast = pArray->pData + pArray->nCount;
    for (Message_00000001413D37B0* p = pArray->pData; p != pLast; ++pTo, ++p)
        new (pTo) Message_00000001413D37B0(*p);
    pLast = pArray->pData + pArray->nCount;
    for (Message_00000001413D37B0* p = pArray->pData; p != pLast; ++p)
        p->Destroy();
    if (!pArray->bBorrowed)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pArray->pData = pNewData;
    pArray->bBorrowed = 0;
}
