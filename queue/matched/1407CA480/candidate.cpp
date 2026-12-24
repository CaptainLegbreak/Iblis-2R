#include "D2R/Allocator.h"

struct Storage_1407CB210;
void* sub_00000001407CB210(int nOp, Storage_1407CB210* pSrc, void* pDst);   // 0x00000001407CB210
struct Storage_1407CB2F0;
void* sub_00000001407CB2F0(int nOp, Storage_1407CB2F0* pSrc, void* pDst);   // 0x00000001407CB2F0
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
struct Value_1407CA480
{
    String_1400357E0 tName;                 // 0x00
    unsigned char aUnknown28[0x90];   // 0x28
    int nValueB8;   // 0xB8
    bool bValueBC;   // 0xBC

    Value_1407CA480(const Value_1407CA480& o)
    {
        sub_00000001400F2880(&tName, reinterpret_cast<const View_1400F2880*>(&o));
        nValueB8 = o.nValueB8;
        bValueBC = o.bValueBC;
    }
};
int sub_00000001407C3F20();   // 0x00000001407C3F20

struct Name_1407CA480
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407CA480() : pData(nullptr), nSize(0) {}
};
struct Info_1407CA480
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407CA480 tName;                        // 0x08

    Info_1407CA480(int nSignature, int nType, Name_1407CA480 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1407CA480
{
    void* pfManager;                        // 0x00
    Value_1407CA480* pValue;                          // 0x08
};

// The manager of a 0xC0-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001407CA480
void* sub_00000001407CA480(int nOp, HeapStorage_1407CA480* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xC0, 16);
        static_cast<HeapStorage_1407CA480*>(pDst)->pValue = pMemory ? new (pMemory) Value_1407CA480(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1407CA480*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407CB210 : (void*)&sub_00000001407CB2F0;
    case 1:
        static_cast<HeapStorage_1407CA480*>(pDst)->pValue = pSrc->pValue;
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

        *static_cast<Info_1407CA480*>(pDst) = Info_1407CA480(sub_00000001407C3F20(), sub_00000001407C3F20(), Name_1407CA480());
        return nullptr;
    }
    }
    return nullptr;
}
