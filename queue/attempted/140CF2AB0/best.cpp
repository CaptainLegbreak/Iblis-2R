struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_140CF2AB0
{
    void* p00;
    void* p08;
    void* pChild;          // 0x10
    void* p18;
    char* pName;           // 0x20
    long long nLength;     // 0x28
    long long nCapacity;   // 0x30
};
void sub_0000000140CF2B40(Node_140CF2AB0* pThis, void* pChild);   // 0x0000000140CF2B40

// Scalar deleting destructor: frees the name, releases the child, then frees the node when asked.
// 0x0000000140CF2AB0
Node_140CF2AB0* sub_0000000140CF2AB0(Node_140CF2AB0* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        char* pName = pThis->pName;
        sub_0000000140BB4BD0()->Free(pName);
    }
    if (pThis->pChild)
        sub_0000000140CF2B40(pThis, pThis->pChild);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
