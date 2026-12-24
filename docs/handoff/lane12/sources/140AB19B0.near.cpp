
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void* Expand(void* pMemory, unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x00000001405DB460
    void* Allocate(unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140B3AB00
    void* Expand(void* pMemory, unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140B3AB40
    void Slot3() override;   // 0x0000000140B3ABB0
    void Free(void* pMemory) override;   // 0x0000000140B3ABF0
    virtual void Slot5();   // 0x0000000140B3AC30
};

extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// The process allocator, made on first use: 0x140B3AC60's body, which the original has in line twice here.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    static IAllocator_415AEB00* s_pAllocator = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
    return s_pAllocator;
}
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A growing array of bytes.
struct Buffer_140AB19B0
{
    unsigned nSize;                         // 0x00
    unsigned char* pData;                   // 0x08
    unsigned nCapacity;                     // 0x10

    void Reserve(unsigned nMore);
};

// Makes room for nMore bytes: grows by the factor, in place when the allocator can, else by copying to new memory.
// 0x0000000140AB19B0
void Buffer_140AB19B0::Reserve(unsigned nMore)
{
    nMore += nSize;
    if (nMore > nCapacity)
    {
        const unsigned nGrown = (unsigned)(nCapacity * 1.6f);
        unsigned nNew = nMore > nGrown ? nMore : nGrown;
        if (nNew != nSize)
        {
            unsigned char* pOld = pData;
            nCapacity = nNew;
            pData = static_cast<unsigned char*>(GetAllocator()->Expand(pOld, nNew, 16));
            if (!pData)
            {
                pData = static_cast<unsigned char*>(sub_0000000140B3AC60()->Allocate(nNew, 16));
                if (pOld)
                {
                    nNew = nNew < nSize ? nNew : nSize;
                    for (unsigned i = 0; i < nNew; ++i)
                        pData[i] = pOld[i];
                    GetAllocator()->Free(pOld);
                }
            }
        }
    }
}
