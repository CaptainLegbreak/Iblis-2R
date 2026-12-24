#include "D2R/Allocator.h"

struct Storage_1407CB720;
void* sub_00000001407CB720(int nOp, Storage_1407CB720* pSrc, void* pDst);   // 0x00000001407CB720
struct Storage_1407CB800;
void* sub_00000001407CB800(int nOp, Storage_1407CB800* pSrc, void* pDst);   // 0x00000001407CB800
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
// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.

struct Point_1407CA970
{
    float x, y;
    int n;
};
struct Label_1407CA970
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: storage it does not own
    unsigned char aBuffer[0xA0];            // 0x18

    Label_1407CA970(const Label_1407CA970& other);   // 0x00000001400F2880
};
struct Text_1407CA970
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: storage it does not own
    unsigned char aBuffer[0x40];            // 0x18

    Text_1407CA970(const Text_1407CA970& other);   // 0x00000001401F2B60
};
// A name and a text, each copied through its own constructor, then a few plain members.
struct Value_1407CA970
{
    Label_1407CA970 tName;                  // 0x000
    Text_1407CA970 tText;                   // 0x0B8
    Point_1407CA970 tPoint110;              // 0x110
    int nValue11C;                          // 0x11C
    bool bValue120;                         // 0x120
};

int sub_00000001406966B0();   // 0x00000001406966B0

struct Name_1407CA970
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1407CA970() : pData(nullptr), nSize(0) {}
};
struct Info_1407CA970
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1407CA970 tName;                        // 0x08

    Info_1407CA970(int nSignature, int nType, Name_1407CA970 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1407CA970
{
    void* pfManager;                        // 0x00
    Value_1407CA970* pValue;                          // 0x08
};

// The manager of a 0x128-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001407CA970
void* sub_00000001407CA970(int nOp, HeapStorage_1407CA970* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x128, 16);
        static_cast<HeapStorage_1407CA970*>(pDst)->pValue = pMemory ? new (pMemory) Value_1407CA970(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1407CA970*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407CB720 : (void*)&sub_00000001407CB800;
    case 1:
        static_cast<HeapStorage_1407CA970*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1407CA970* pValue = pSrc->pValue;
        if (pValue)
        {
            if (pValue->tText.nCapacity >= 0)
            {
                char* pText = pValue->tText.pData;
                sub_0000000140B3AC60()->Free(pText);
            }
            if (pValue->tName.nCapacity >= 0)
            {
                char* pData = pValue->tName.pData;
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

        *static_cast<Info_1407CA970*>(pDst) = Info_1407CA970(sub_00000001406966B0(), sub_00000001406966B0(), Name_1407CA970());
        return nullptr;
    }
    }
    return nullptr;
}
