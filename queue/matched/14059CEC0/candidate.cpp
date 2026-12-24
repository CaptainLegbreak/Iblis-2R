#include "D2R/Allocator.h"

struct Storage_14059D080;
void* sub_000000014059D080(int nOp, Storage_14059D080* pSrc, void* pDst);   // 0x000000014059D080
struct Storage_14059D170;
void* sub_000000014059D170(int nOp, Storage_14059D170* pSrc, void* pDst);   // 0x000000014059D170
struct Value_14059B620
{
    Value_14059B620(const Value_14059B620& other);   // 0x000000014059C770
};
void sub_000000014047DF50(Value_14059B620* pThis);   // 0x000000014047DF50
// iblis: differs the destructor of the held value, called here as a free function with the value as this
bool sub_000000014059D250(void* pValue, void* pOther);   // 0x000000014059D250
int sub_000000014059C0A0();   // 0x000000014059C0A0

struct Name_14059CEC0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14059CEC0() : pData(nullptr), nSize(0) {}
};
struct Info_14059CEC0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14059CEC0 tName;                        // 0x08

    Info_14059CEC0(int nSignature, int nType, Name_14059CEC0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14059CEC0
{
    void* pfManager;                        // 0x00
    Value_14059B620* pValue;                          // 0x08
};

// The manager of a 0x18-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014059CEC0
void* sub_000000014059CEC0(int nOp, HeapStorage_14059CEC0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x18, 16);
        static_cast<HeapStorage_14059CEC0*>(pDst)->pValue = pMemory ? new (pMemory) Value_14059B620(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14059CEC0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014059D080 : (void*)&sub_000000014059D170;
    case 1:
        static_cast<HeapStorage_14059CEC0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_14059B620* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_000000014047DF50(pValue);
            GetAllocator()->Free(pValue);
        }
        return nullptr;
    }
    case 3:
        return sub_000000014059D250(pSrc->pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_14059CEC0*>(pDst) = Info_14059CEC0(sub_000000014059C0A0(), sub_000000014059C0A0(), Name_14059CEC0());
        return nullptr;
    }
    }
    return nullptr;
}
