struct IAllocator_1406D36E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Array_1406D36E0
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
};

struct Owner_1406D36E0
{
    Array_1406D36E0 first;
    char pad_18[0x1E18 - 0x18];
    Array_1406D36E0 second;
};

// Frees both owned buffers (the second one first) and clears their pointers.
// 0x00000001406D36E0
void sub_00000001406D36E0(Owner_1406D36E0* pThis)
{
    if (pThis->second.nCapacity >= 0)
    {
        reinterpret_cast<IAllocator_1406D36E0*>((char*)&g_0000000141A87F18)->Free(pThis->second.pData);
        pThis->second.pData = nullptr;
    }
    if (pThis->first.nCapacity >= 0)
    {
        reinterpret_cast<IAllocator_1406D36E0*>((char*)&g_0000000141A87F18)->Free(pThis->first.pData);
        pThis->first.pData = nullptr;
    }
}
