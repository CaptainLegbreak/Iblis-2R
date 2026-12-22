#include "D2R/Allocator.h"

struct Storage_14083C8E0;
void* sub_000000014083C8E0(int nOp, Storage_14083C8E0* pSrc, void* pDst);   // 0x000000014083C8E0
struct Storage_14083C9C0;
void* sub_000000014083C9C0(int nOp, Storage_14083C9C0* pSrc, void* pDst);   // 0x000000014083C9C0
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
};
struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};
// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.

struct Point_14083BB30
{
    float x, y;
    int n;
};
struct Label_14083BB30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: storage it does not own
    unsigned char aBuffer[0xA0];            // 0x18

    Label_14083BB30(const Label_14083BB30& other);   // 0x0000000140111C30
};
struct Text_14083BB30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: storage it does not own
    unsigned char aBuffer[0x40];            // 0x18

    Text_14083BB30(const Text_14083BB30& other);   // 0x0000000140237810
};
// A name and a text, each copied through its own constructor, then a few plain members.
struct Value_14083BB30
{
    Label_14083BB30 tName;                  // 0x000
    Text_14083BB30 tText;                   // 0x0B8
    Point_14083BB30 tPoint110;              // 0x110
    int nValue11C;                          // 0x11C
    bool bValue120;                         // 0x120
};

int sub_0000000140706300();   // 0x0000000140706300

struct Name_14083BB30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083BB30() : pData(nullptr), nSize(0) {}
};
struct Info_14083BB30
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083BB30 tName;                        // 0x08

    Info_14083BB30(int nSignature, int nType, Name_14083BB30 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14083BB30
{
    void* pfManager;                        // 0x00
    Value_14083BB30* pValue;                          // 0x08
};

// The manager of a 0x128-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014083BB30
void* sub_000000014083BB30(int nOp, HeapStorage_14083BB30* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x128, 16);
        static_cast<HeapStorage_14083BB30*>(pDst)->pValue = pMemory ? new (pMemory) Value_14083BB30(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14083BB30*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C8E0 : (void*)&sub_000000014083C9C0;
    case 1:
        static_cast<HeapStorage_14083BB30*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_14083BB30* pValue = pSrc->pValue;
        if (pValue)
        {
            if (pValue->tText.nCapacity >= 0)
            {
                char* pText = pValue->tText.pData;
                sub_0000000140BB4BD0()->Free(pText);
            }
            if (pValue->tName.nCapacity >= 0)
            {
                char* pData = pValue->tName.pData;
                sub_0000000140BB4BD0()->Free(pData);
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

        *static_cast<Info_14083BB30*>(pDst) = Info_14083BB30(sub_0000000140706300(), sub_0000000140706300(), Name_14083BB30());
        return nullptr;
    }
    }
    return nullptr;
}
