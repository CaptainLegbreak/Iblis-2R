struct IAllocator_140663960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Array_140663960
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
};

struct Owner_140663960
{
    Array_140663960 first;
    char pad_18[0x1E18 - 0x18];
    Array_140663960 second;
};

// Frees both owned buffers (the second one first) and clears their pointers.
// 0x0000000140663960
void sub_0000000140663960(Owner_140663960* pThis)
{
    if (pThis->second.nCapacity >= 0)
    {
        reinterpret_cast<IAllocator_140663960*>((char*)&g_0000000141998D18)->Free(pThis->second.pData);
        pThis->second.pData = nullptr;
    }
    if (pThis->first.nCapacity >= 0)
    {
        reinterpret_cast<IAllocator_140663960*>((char*)&g_0000000141998D18)->Free(pThis->first.pData);
        pThis->first.pData = nullptr;
    }
}
