#include "D2R/Allocator.h"

struct Storage_140859240;
void* sub_0000000140859240(int nOp, Storage_140859240* pSrc, void* pDst);   // 0x0000000140859240
struct Storage_140859320;
void* sub_0000000140859320(int nOp, Storage_140859320* pSrc, void* pDst);   // 0x0000000140859320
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
};
struct View_1400F2880
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pSource);   // 0x00000001400F2880
int sub_000000014052C280();   // 0x000000014052C280

struct Name_140856630
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140856630() : pData(nullptr), nSize(0) {}
};
struct Info_140856630
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140856630 tName;                        // 0x08

    Info_140856630(int nSignature, int nType, Name_140856630 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct Value_140856630
{
    String_1400357E0 tName;                 // 0x00
    unsigned char aUnknown28[0x90];         // 0x28 (not copied by the copy below)
    bool bFlag;                             // 0xB8

    Value_140856630(const Value_140856630& o)
    {
        sub_00000001400F2880(&tName, reinterpret_cast<const View_1400F2880*>(&o));
        bFlag = o.bFlag;
    }
};

struct HeapStorage_140856630
{
    void* pfManager;                        // 0x00
    Value_140856630* pValue;                // 0x08
};

// The manager of a 0xC0-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140856630
void* sub_0000000140856630(int nOp, HeapStorage_140856630* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xC0, 16);
        Value_140856630* pValue = static_cast<Value_140856630*>(pMemory);
        static_cast<HeapStorage_140856630*>(pDst)->pValue = pValue ? new (pValue) Value_140856630(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140856630*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140859240 : (void*)&sub_0000000140859320;
    case 1:
        static_cast<HeapStorage_140856630*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_1400357E0* pValue = &pSrc->pValue->tName;
        if (pValue)
        {
            if ((long long)pValue->nCapacity >= 0)
            {
                char* pData = pValue->pData;
                sub_0000000140B3AC60()->Free(pData);
            }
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

        *static_cast<Info_140856630*>(pDst) = Info_140856630(sub_000000014052C280(), sub_000000014052C280(), Name_140856630());
        return nullptr;
    }
    }
    return nullptr;
}
