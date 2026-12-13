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

void sub_0000000141481B00(void* pObject);   // 0x0000000141481B00

struct Owner_1414858B0
{
    unsigned char aUnknown00[0x10];
    void* pObject;   // 0x10
};

// Destroys and frees the owned object.
// 0x00000001414858B0
void sub_00000001414858B0(Owner_1414858B0* pOwner)
{
    void* pObject = pOwner->pObject;
    if (pObject)
    {
        sub_0000000141481B00(pObject);
        GetAllocator()->Free(pObject);
    }
}
