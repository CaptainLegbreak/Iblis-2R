struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

// A small vector with inline storage: its buffer is on the heap while the capacity word is not negative.
struct VectorA_1406D3740
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x1E18 - 0x18];            // 0x18

    void Assign(VectorA_1406D3740* pOther);   // 0x00000001406D5AE0

    __forceinline VectorA_1406D3740& operator=(VectorA_1406D3740&& tOther)
    {
        if (this != &tOther)
        {
            if (nCapacity >= 0)
            {
                ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pData);
                pData = nullptr;
            }
            Assign(&tOther);
        }
        return *this;
    }
};

struct VectorB_1406D3740
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x2630 - 0x1E18 - 0x18];   // 0x18

    void Assign(VectorB_1406D3740* pOther);   // 0x00000001406D59D0

    __forceinline VectorB_1406D3740& operator=(VectorB_1406D3740&& tOther)
    {
        if (this != &tOther)
        {
            if (nCapacity >= 0)
            {
                ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pData);
                pData = nullptr;
            }
            Assign(&tOther);
        }
        return *this;
    }
};

struct Object_1406D3740
{
    VectorA_1406D3740 tFirst;               // 0x0000
    VectorB_1406D3740 tSecond;              // 0x1E18
    int nValue2630;                         // 0x2630
    int nValue2634;                         // 0x2634
};

// Move assignment: moves both small vectors, then copies the two values after them.
// 0x00000001406D3740
Object_1406D3740* sub_00000001406D3740(Object_1406D3740* pThis, Object_1406D3740* pOther)
{
    pThis->tFirst = static_cast<VectorA_1406D3740&&>(pOther->tFirst);
    pThis->tSecond = static_cast<VectorB_1406D3740&&>(pOther->tSecond);
    pThis->nValue2630 = pOther->nValue2630;
    pThis->nValue2634 = pOther->nValue2634;
    return pThis;
}
