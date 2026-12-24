// Deleting destructor: frees the owned buffer, runs the base destructor, then frees the object if asked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_0000000140498E30
{
    char _unk0x000[0x1D8];
    void* pData;                    // 0x1D8
    unsigned long long nCount;      // 0x1E0
    long long nCapacity;            // 0x1E8, negative: storage not owned
};

struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};

// 0x0000000140498E30
Object_0000000140498E30* sub_0000000140498E30(Object_0000000140498E30* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    ((Widget_1405FEA90*)(reinterpret_cast<char*>(pThis)))->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x208);
    }
    return pThis;
}
