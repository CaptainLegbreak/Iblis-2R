// iblis: std:c++17
// Makes a layout object in one block from the allocator: a header with the next id, a copy of the description, its
// elements and their names (each copied after the elements, cut to fit the block).
#include <intrin.h>
#include <malloc.h>
#include <string.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct Error_140A48600
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_140A48600() {}
    explicit Error_140A48600(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

struct Element_140A42090
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    const char* szName;                     // 0x10
    unsigned long long n18;                 // 0x18
};

struct LayoutHead_140A42090
{
    unsigned long long n00;                 // 0x00
    unsigned int nElements;                 // 0x08
};

struct Layout_140A42090
{
    LayoutHead_140A42090 tHead;             // 0x00
    const Element_140A42090* pElements;     // 0x10
};

struct Header_140A42090
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    const Layout_140A42090* pLayout = nullptr;              // 0x08
};

struct LayoutObject_140A42090 : Header_140A42090
{
    Layout_140A42090 tLayout;               // 0x10
    // the elements follow at 0x28, then their names
};

struct Device_140A42090
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010

    Error_140A48600 sub_0000000140A42090(const Layout_140A42090* pDesc, LayoutObject_140A42090** ppObject);
};

// Room for a string in the block: where it starts and how much is left.
struct Room_140A42090
{
    char* szData;
    unsigned long long nRoom;

    // Copies a string, cut to fit and ended with a zero.
    void Copy(const char* szFrom)
    {
        const unsigned long long nLength = strlen(szFrom);
        if (nRoom)
        {
            unsigned long long n = nRoom - 1;
            if (nLength < n)
                n = nLength;
            memcpy(szData, szFrom, n);
            szData[n] = 0;
        }
    }
};

// 0x0000000140A42090
Error_140A48600 Device_140A42090::sub_0000000140A42090(const Layout_140A42090* pDesc, LayoutObject_140A42090** ppObject)
{
    const unsigned int nElements = pDesc->tHead.nElements;
    IAllocator_415AEB00* pAlloc = pAllocator;
    unsigned long long nSize = sizeof(LayoutObject_140A42090) + nElements * sizeof(Element_140A42090);
    unsigned long long* aOffsets = (unsigned long long*)_alloca(nElements * sizeof(unsigned long long));
    for (unsigned int i = 0; i < pDesc->tHead.nElements; ++i)
    {
        const char* szName = pDesc->pElements[i].szName;
        if (szName)
        {
            const unsigned long long nAt = nSize;
            nSize += strlen(szName) + 1;
            aOffsets[i] = nAt;
        }
    }
    LayoutObject_140A42090* pObject = (LayoutObject_140A42090*)pAlloc->Allocate(nSize, 16);
    new (pObject) Header_140A42090();
    Element_140A42090* pElements = (Element_140A42090*)(pObject + 1);
    {
        unsigned long long n = pDesc->tHead.nElements;
        const Element_140A42090* pFrom = pDesc->pElements;
        for (unsigned long long i = 0; i < n; ++i)
            pElements[i] = pFrom[i];
    }
    Layout_140A42090* pLayout = &pObject->tLayout;
    pLayout->tHead = pDesc->tHead;
    pObject->pLayout = pLayout;
    pLayout->pElements = pElements;
    for (unsigned int i = 0; i < pDesc->tHead.nElements; ++i)
    {
        const char* szName = pDesc->pElements[i].szName;
        if (szName)
        {
            Room_140A42090 tRoom = { (char*)pObject + aOffsets[i], nSize - aOffsets[i] };
            tRoom.Copy(szName);
            pElements[i].szName = tRoom.szData;
        }
    }
    *ppObject = pObject;
    return Error_140A48600(0);
}
