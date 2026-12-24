#include <atomic>
#include <new>
#include "D2R/Allocator.h"

struct Storage_1407CB3C0;
void* sub_00000001407CB3C0(int nOp, Storage_1407CB3C0* pSrc, void* pDst);   // 0x00000001407CB3C0
struct Storage_1407CB4A0;
void* sub_00000001407CB4A0(int nOp, Storage_1407CB4A0* pSrc, void* pDst);   // 0x00000001407CB4A0
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
    __forceinline String_1400357E0(const String_1400357E0& o);
};
struct View_1400F2880
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pSource);   // 0x00000001400F2880
int sub_00000001404CEA80();   // 0x00000001404CEA80

__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& o) { sub_00000001400F2880(this, reinterpret_cast<const View_1400F2880*>(&o)); }
struct Object_140C21930;
void sub_00000001404CB1C0(Object_140C21930* pThis);   // 0x00000001404CB1C0
struct Name_1407CA670
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407CA670() : pData(nullptr), nSize(0) {}
};
struct Info_1407CA670
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407CA670 tName;                        // 0x08

    Info_1407CA670(int nSignature, int nType, Name_1407CA670 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Counts_1407CA670
{
    virtual void Slot0();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};
// Takes a reference only while the object is still alive.
inline bool TryAddRef(Counts_1407CA670* pCounts)
{
    int nCount = pCounts->nUses.load();
    while (nCount != 0)
    {
        if (pCounts->nUses.compare_exchange_strong(nCount, nCount + 1))
            return true;
    }
    return false;
}
struct Shared_1407CA670
{
    void* pObject;                          // 0x00
    Counts_1407CA670* pCounts;              // 0x08
    __forceinline Shared_1407CA670(const Shared_1407CA670& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        if (pCounts && !TryAddRef(pCounts))
            pObject = nullptr;
    }
};
struct Value_1407CA670
{
    String_1400357E0 tName;                 // 0x00
    unsigned char aUnknown28[0x90];         // 0x28 (not copied by the copy below)
    Shared_1407CA670 tShared;               // 0xB8

    Value_1407CA670(const Value_1407CA670& o) : tName(o.tName), tShared(o.tShared) {}
};

struct HeapStorage_1407CA670
{
    void* pfManager;                        // 0x00
    Value_1407CA670* pValue;                // 0x08
};

inline Value_1407CA670* Clone(void* pMemory, const Value_1407CA670& tFrom)
{
    if (!pMemory)
        return nullptr;
    return new (pMemory) Value_1407CA670(tFrom);
}
// The manager of a 0xC8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001407CA670
void* sub_00000001407CA670(int nOp, HeapStorage_1407CA670* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xC8, 16);
        Value_1407CA670* pValue = static_cast<Value_1407CA670*>(pMemory);
        static_cast<HeapStorage_1407CA670*>(pDst)->pValue = Clone(pValue, *pSrc->pValue);
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1407CA670*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407CB3C0 : (void*)&sub_00000001407CB4A0;
    case 1:
        static_cast<HeapStorage_1407CA670*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1407CA670* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_00000001404CB1C0(reinterpret_cast<Object_140C21930*>(pValue));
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

        *static_cast<Info_1407CA670*>(pDst) = Info_1407CA670(sub_00000001404CEA80(), sub_00000001404CEA80(), Name_1407CA670());
        return nullptr;
    }
    }
    return nullptr;
}
