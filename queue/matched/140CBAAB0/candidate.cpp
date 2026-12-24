#include <new>

struct Heap_140CBAAB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416B0E90[];   // 0x00000001416B0E90

void* sub_0000000140622C40(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140622C40

struct Base_140622C40
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x200];

    Base_140622C40(void* pFirst, void* pSecond)
    {
        sub_0000000140622C40(this, pFirst, pSecond);
    }
};

struct Object_140CBAAB0 : Base_140622C40
{
    void* pValue208;                        // 0x208
    bool bValue210;                         // 0x210, cleared with the next byte as one word store
    bool bValue211;                         // 0x211
    char _unk0x212[0x0E];
    long long nTimeout;                     // 0x220

    Object_140CBAAB0(void* pFirst, void* pSecond) : Base_140622C40(pFirst, pSecond)
    {
        pValue208 = nullptr;
        pVtbl = g_00000001416B0E90;
        nTimeout = 5000000000LL;
        bValue210 = false;
        bValue211 = false;
    }
};

typedef unsigned long long size_t;

// Allocates the 0x228-byte object from the game heap, constructs its base from the two arguments, then sets its own
// vtable, clears its fields and sets the timeout to 5,000,000,000.
// 0x0000000140CBAAB0
void* sub_0000000140CBAAB0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140CBAAB0*>((char*)&g_0000000141998D18)->Alloc(0x228, 4);
    if (pMemory)
        return new (pMemory) Object_140CBAAB0(pFirst, pSecond);
    return nullptr;
}
