struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// A heap string: its characters are freed only when the capacity is not negative (negative: storage not owned).
struct String_140C60930
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_140C60930()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A tagged value: types 4 and 5 own a heap string, type 6 holds a pointer.
struct Value_140C60930
{
    char pad0[0x18];
    void* pValue;                           // 0x18
    int nType;                              // 0x20
};

// Makes the value a pointer (type 6), first freeing the string it owned.
// 0x0000000140C60930
void sub_0000000140C60930(Value_140C60930* pThis, void* pValue)
{
    if (pThis->nType != 6)
    {
        switch (pThis->nType)
        {
        case 4:
        case 5:
        {
            String_140C60930* pString = (String_140C60930*)pThis->pValue;
            if (pString)
            {
                pString->~String_140C60930();
                GetAllocator()->Free(pString);
            }
            break;
        }
        }
        pThis->nType = 6;
    }
    pThis->pValue = pValue;
}
