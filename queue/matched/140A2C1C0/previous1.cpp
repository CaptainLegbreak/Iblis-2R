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

struct sub_0000000140A29E80_Node;
void sub_0000000140A389F0(sub_0000000140A29E80_Node* pNode);   // 0x0000000140A389F0
void sub_0000000140A333B0(sub_0000000140A29E80_Node* pNode);   // 0x0000000140A333B0
extern const char g_0000000141766740[];   // 0x0000000141766740
extern const char g_0000000141765F88[];   // 0x0000000141765F88

struct Object_140A2C1C0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x18];
    const void* pSecondVtbl;                // 0x20
};

// Scalar deleting destructor (compiler-made in the original): resets both vtables, runs the two destructor steps,
// then frees the object when asked to.
// 0x0000000140A2C1C0
Object_140A2C1C0* sub_0000000140A2C1C0(Object_140A2C1C0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141766740;
    pObject->pSecondVtbl = g_0000000141765F88;
    sub_0000000140A389F0(reinterpret_cast<sub_0000000140A29E80_Node*>(pObject));
    sub_0000000140A333B0(reinterpret_cast<sub_0000000140A29E80_Node*>(pObject));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
