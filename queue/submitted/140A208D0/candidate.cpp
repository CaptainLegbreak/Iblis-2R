// A heap that hands out fixed-size pages and marks the used ones in a bitmap: sets the base up, then takes the bitmap,
// one bit a page, from the allocator.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Allocator_140A208D0
{
    virtual void Slot00();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};

// Slot 0 stands for the compiler's deleting destructor.
struct Heap_140A208D0
{
    Heap_140A208D0(Allocator_140A208D0* pAllocator);   // 0x0000000140A16D60
    virtual void* Destroy(unsigned int nFlags);
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;

    char pad08[0x28];
    Allocator_140A208D0* pAllocator;        // 0x30
    char pad38[0x40];
    unsigned int nPageSize;                 // 0x78
    unsigned int n7C;                       // 0x7C
    unsigned int n80;                       // 0x80
    char pad84[0x34];                       // 0x84
};

struct Links_140A208D0
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
};

struct PageHeap_140A208D0 : Heap_140A208D0
{
    Links_140A208D0 tLinks = {};            // 0xB8
    void* pBits = nullptr;                  // 0xC8
    unsigned int nPages;                    // 0xD0
    alignas(8) unsigned int nSize;          // 0xD8
    void* pE0 = nullptr;                    // 0xE0
    void* pE8 = nullptr;                    // 0xE8
    unsigned int nF0;                       // 0xF0
    unsigned int nF4;                       // 0xF4
    unsigned int nF8 = 0;                   // 0xF8

    PageHeap_140A208D0(unsigned int nSize, unsigned int nPageSize, unsigned int nF0, unsigned int nF4, Allocator_140A208D0* pAllocator);
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140A209C0
    void Slot08() override;                 // 0x0000000140A20C50
    void Slot10() override;                 // 0x0000000140A20CB0
};
// 0x0000000140A208D0
PageHeap_140A208D0::PageHeap_140A208D0(unsigned int nSize, unsigned int nPageSize, unsigned int nF0, unsigned int nF4, Allocator_140A208D0* pAllocator)
    : Heap_140A208D0(pAllocator), nSize(nSize), nF0(nF0), nF4(nF4)
{
    this->nPageSize = nPageSize;
    n7C = 1;
    n80 = 1;
    nPages = (nSize + nPageSize - 1) / nPageSize;
    unsigned long long nBytes = (unsigned long long)(nPages + 7) / 8;
    pBits = this->pAllocator->Allocate(nBytes, 0x10);
    memset(pBits, 0, nBytes);
}
