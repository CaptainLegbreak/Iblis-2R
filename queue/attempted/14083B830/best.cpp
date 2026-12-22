#include "D2R/Allocator.h"

struct Storage_14083C580;
void* sub_000000014083C580(int nOp, Storage_14083C580* pSrc, void* pDst);   // 0x000000014083C580
struct Storage_14083C660;
void* sub_000000014083C660(int nOp, Storage_14083C660* pSrc, void* pDst);   // 0x000000014083C660
struct Payload_1402A5F60
{
    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};
void sub_0000000140539A60(Payload_1402A5F60* pThis);   // 0x0000000140539A60
// iblis: differs the destructor of the held value, called here as a free function with the value as this
int sub_000000014053D320();   // 0x000000014053D320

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
struct HeapStorage_14083B830
{
    void* pfManager;                        // 0x00
    Payload_1402A5F60* pValue;                          // 0x08
};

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
        static_cast<HeapStorage_14083B830*>(pDst)->pValue = pMemory ? new (pMemory) Payload_1402A5F60(*pSrc->pValue) : nullptr;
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
        Payload_1402A5F60* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_0000000140539A60(pValue);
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
