// iblis: eh:sc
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

// The inlined operator delete[]: frees through the default allocator unless null.
inline void FreeArray_1415369E0(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct sub_0000000141537B70_Node
{
    void* pLeft;
    sub_0000000141537B70_Node* pParent;
};
struct sub_0000000141537B70_Scary
{
    sub_0000000141537B70_Node* pHead;
};
void sub_0000000141537AD0(sub_0000000141537B70_Scary* pScary, void* pAllocator, sub_0000000141537B70_Node* pRoot);   // 0x0000000141537AD0
void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

void sub_00000001415DBC20();   // 0x00000001415DBC20
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));
struct Instance_141536450
{
    Instance_141536450()
    {
        atexit(sub_00000001415DBC20);
    }
    void* pData;
};
Instance_141536450* sub_0000000141536450();   // 0x0000000141536450

// One 8-byte entry of the owned array; its destructor is out of line.
struct Entry_1415364B0
{
    void* pValue;
    ~Entry_1415364B0();   // 0x00000001415364B0
    static void operator delete[](void* pMemory) { FreeArray_1415369E0(pMemory); }
};

struct Value_1415369E0
{
    void* pData;                    // 0x00
    union
    {
        signed char nType;          // 0x08
        unsigned int nBits;         // 0x08, bit 0x100: the string is owned
    };
    Entry_1415364B0* pEntries;      // 0x10
};

// Frees what a value owns: an owned string for type 4, a map for types 6 and 7, then the entry array.
// 0x00000001415369E0
void sub_00000001415369E0(Value_1415369E0* pValue) noexcept
{
    switch (pValue->nType)
    {
    case 4:
        if (pValue->nBits & 0x100)
            static_cast<IAllocator*>(sub_0000000141536450()->pData)->Free(pValue->pData);
        break;
    case 6:
    case 7:
    {
        sub_0000000141537B70_Scary* pMap = static_cast<sub_0000000141537B70_Scary*>(pValue->pData);
        if (pMap)
        {
            sub_0000000141537AD0(pMap, pMap, pMap->pHead->pParent);
            sub_00000001407C3A90(pMap->pHead, 0x48);
            GetAllocator()->Free(pMap);
        }
        break;
    }
    }
    delete[] pValue->pEntries;
}
