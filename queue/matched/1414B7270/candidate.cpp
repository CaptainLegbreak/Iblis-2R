struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

class Owned_1414B7270
{
public:
    virtual void Slot0();
    virtual void* Destroy(unsigned int nFlags);
};

struct Holder_1414B7270
{
    void* pVtbl;                            // 0x00
    Owned_1414B7270* pFirst;                // 0x08
    Owned_1414B7270* pSecond;               // 0x10
};

// Scalar deleting destructor: destroys the two owned objects (second first), then frees the holder on the default
// allocator when bit 0 of nFlags asks for it.
// 0x00000001414B7270
Holder_1414B7270* sub_00000001414B7270(Holder_1414B7270* pThis, unsigned int nFlags)
{
    if (pThis->pSecond)
        pThis->pSecond->Destroy(1);
    if (pThis->pFirst)
        pThis->pFirst->Destroy(1);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
