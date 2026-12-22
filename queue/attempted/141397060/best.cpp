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
    const void* pVtbl;                      // 0x00
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// std::string (MSVC layout).
struct StdString_141397060
{
    union
    {
        char aBuffer[16];
        char* pData;
    };                                      // 0x00
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    void Tidy()
    {
        if (nCapacity >= 16)
            sub_00000001407C3A90(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 15;
        aBuffer[0] = 0;
    }
};

// A value of one of eleven kinds: kinds 1 to 10 own a block, kind 11 an array of strings.
struct Value_141397060
{
    void* pData;                            // 0x00
    bool b08;                               // 0x08
    char pad09[3];
    char nKind;                             // 0x0C
    int nCount;                             // 0x10

    void Clear();
};

// Frees what the value owns and resets it to empty.
// 0x0000000141397060
void Value_141397060::Clear()
{
    switch (nKind)
    {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        if (pData)
            GetAllocator()->Free(pData);
        pData = nullptr;
        break;
    case 11:
    {
        for (int i = 0; i < nCount; ++i)
        {
            StdString_141397060* pString = ((StdString_141397060**)pData)[i];
            if (pString)
            {
                pString->Tidy();
                GetAllocator()->Free(pString);
            }
        }
        IAllocator* pAllocator = GetAllocator();
        if (pData)
            pAllocator->Free(pData);
        pData = nullptr;
        break;
    }
    }
    nCount = 0;
    b08 = false;
    nKind = 0;
}
