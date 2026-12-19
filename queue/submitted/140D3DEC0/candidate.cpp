struct Heap_140D3DEC0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_000000014179E448[];   // 0x000000014179E448

void* sub_00000001406927D0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406927D0

struct Base_1406927D0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x200];

    Base_1406927D0(void* pFirst, void* pSecond)
    {
        sub_00000001406927D0(this, pFirst, pSecond);
    }
};

struct Object_140D3DEC0 : Base_1406927D0
{
    void* pValue208;                        // 0x208
    bool bValue210;                         // 0x210, cleared with the next byte as one word store
    bool bValue211;                         // 0x211
    char _unk0x212[0x0E];
    long long nTimeout;                     // 0x220

    Object_140D3DEC0(void* pFirst, void* pSecond) : Base_1406927D0(pFirst, pSecond)
    {
        pValue208 = nullptr;
        pVtbl = g_000000014179E448;
        nTimeout = 5000000000LL;
        bValue210 = false;
        bValue211 = false;
    }
};

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

// Allocates the 0x228-byte object from the game heap, constructs its base from the two arguments, then sets its own
// vtable, clears its fields and sets the timeout to 5,000,000,000.
// 0x0000000140D3DEC0
void* sub_0000000140D3DEC0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140D3DEC0*>(g_0000000141A87F18)->Alloc(0x228, 4);
    if (pMemory)
        return new (pMemory) Object_140D3DEC0(pFirst, pSecond);
    return nullptr;
}
