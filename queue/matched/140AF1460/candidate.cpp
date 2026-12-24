#include <new>
struct IAllocator_140AF1460
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Storage_140AF1460
{
    IAllocator_140AF1460* pAllocator;       // 0x00
};

#pragma pack(push, 1)
struct Header_140AF1460
{
    short nVersion;                         // 0x00
    unsigned char n02;                      // 0x02
    struct K1 { unsigned long long n; K1() : n(0) {} };
    struct K { K1 a[2]; bool c; K() : c(0) {} } tKey;   // 0x03
    long long n14;                          // 0x14

    Header_140AF1460()
    {
        n02 = 0;
        n14 = -1;
        nVersion = 1;
    }
};
#pragma pack(pop)

struct Context_140AF1510
{
    Storage_140AF1460* pStorage;            // 0x00
    char pad_0008[0x20];
    unsigned char* pBegin;                  // 0x28
    unsigned char* pCurrent;                // 0x30
    unsigned char* pEnd;                    // 0x38

    unsigned int sub_0000000140AF1460();   // 0x0000000140AF1460
};
unsigned int sub_0000000140AF1510(Context_140AF1510* pTable);   // 0x0000000140AF1510

// Makes room for a full table, starts it with an empty header and goes on to fill it; returns what that returns.
// 0x0000000140AF1460
unsigned int Context_140AF1510::sub_0000000140AF1460()
{
    const unsigned int nSize = 0x10000C;
    if ((unsigned int)(pEnd - pBegin) < nSize)
    {
        pStorage->pAllocator->Free(pBegin);
        pBegin = nullptr;
        pCurrent = nullptr;
        pEnd = nullptr;
    }
    if (!pBegin)
    {
        pBegin = (unsigned char*)pStorage->pAllocator->Allocate(nSize, 16);
        pCurrent = pBegin + sizeof(Header_140AF1460);
        pEnd = pBegin + nSize;
    }
    new (pBegin) Header_140AF1460;
    return sub_0000000140AF1510(this);
}
