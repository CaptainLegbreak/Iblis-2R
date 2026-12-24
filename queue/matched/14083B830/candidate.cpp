#include <atomic>
#include <new>
#include "D2R/Allocator.h"

struct Storage_14083C580;
void* sub_000000014083C580(int nOp, Storage_14083C580* pSrc, void* pDst);   // 0x000000014083C580
struct Storage_14083C660;
void* sub_000000014083C660(int nOp, Storage_14083C660* pSrc, void* pDst);   // 0x000000014083C660
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
    __forceinline String_140035890(const String_140035890& o);
};
struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pSource);   // 0x0000000140111C30
int sub_000000014053D320();   // 0x000000014053D320

__forceinline String_140035890::String_140035890(const String_140035890& o) { sub_0000000140111C30(this, reinterpret_cast<const View_140111C30*>(&o)); }
struct Object_140C9D400;
void sub_0000000140539A60(Object_140C9D400* pThis);   // 0x0000000140539A60
struct Name_14083B830
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083B830() : pData(nullptr), nSize(0) {}
};
struct Info_14083B830
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083B830 tName;                        // 0x08

    Info_14083B830(int nSignature, int nType, Name_14083B830 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Counts_14083B830
{
    virtual void Slot0();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};
// Takes a reference only while the object is still alive.
inline bool TryAddRef(Counts_14083B830* pCounts)
{
    int nCount = pCounts->nUses.load();
    while (nCount != 0)
    {
        if (pCounts->nUses.compare_exchange_strong(nCount, nCount + 1))
            return true;
    }
    return false;
}
struct Shared_14083B830
{
    void* pObject;                          // 0x00
    Counts_14083B830* pCounts;              // 0x08
    __forceinline Shared_14083B830(const Shared_14083B830& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        if (pCounts && !TryAddRef(pCounts))
            pObject = nullptr;
    }
};
struct Value_14083B830
{
    String_140035890 tName;                 // 0x00
    unsigned char aUnknown28[0x90];         // 0x28 (not copied by the copy below)
    Shared_14083B830 tShared;               // 0xB8

    Value_14083B830(const Value_14083B830& o) : tName(o.tName), tShared(o.tShared) {}
};

struct HeapStorage_14083B830
{
    void* pfManager;                        // 0x00
    Value_14083B830* pValue;                // 0x08
};

inline Value_14083B830* Clone(void* pMemory, const Value_14083B830& tFrom)
{
    if (!pMemory)
        return nullptr;
    return new (pMemory) Value_14083B830(tFrom);
}
// The manager of a 0xC8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014083B830
void* sub_000000014083B830(int nOp, HeapStorage_14083B830* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xC8, 16);
        Value_14083B830* pValue = static_cast<Value_14083B830*>(pMemory);
        static_cast<HeapStorage_14083B830*>(pDst)->pValue = Clone(pValue, *pSrc->pValue);
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14083B830*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C580 : (void*)&sub_000000014083C660;
    case 1:
        static_cast<HeapStorage_14083B830*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_14083B830* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_0000000140539A60(reinterpret_cast<Object_140C9D400*>(pValue));
            GetAllocator()->Free(pValue);
        }
        return nullptr;
    }
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_14083B830*>(pDst) = Info_14083B830(sub_000000014053D320(), sub_000000014053D320(), Name_14083B830());
        return nullptr;
    }
    }
    return nullptr;
}
