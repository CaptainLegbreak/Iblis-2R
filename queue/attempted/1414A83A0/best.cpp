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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

// The inlined operator delete[]: frees through the default allocator unless null.
inline void FreeArray_1414A83A0(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct sub_00000001414A9530_Node
{
    void* pLeft;
    sub_00000001414A9530_Node* pParent;
};
struct sub_00000001414A9530_Scary
{
    sub_00000001414A9530_Node* pHead;
};
void sub_00000001414A9490(sub_00000001414A9530_Scary* pScary, void* pAllocator, sub_00000001414A9530_Node* pRoot);   // 0x00000001414A9490
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

void sub_000000014154D350();   // 0x000000014154D350
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));
struct Instance_1414A7E10
{
    Instance_1414A7E10()
    {
        atexit(sub_000000014154D350);
    }
    void* pData;
};
Instance_1414A7E10* sub_00000001414A7E10();   // 0x00000001414A7E10

// One 8-byte entry of the owned array; its destructor is out of line.
struct Entry_1414A7E70
{
    void* pValue;
    ~Entry_1414A7E70();   // 0x00000001414A7E70
    static void operator delete[](void* pMemory) { FreeArray_1414A83A0(pMemory); }
};

struct Value_1414A83A0
{
    void* pData;                    // 0x00
    union
    {
        signed char nType;          // 0x08
        unsigned int nBits;         // 0x08, bit 0x100: the string is owned
    };
    Entry_1414A7E70* pEntries;      // 0x10
};

// Frees what a value owns: an owned string for type 4, a map for types 6 and 7, then the entry array.
// 0x00000001414A83A0
void sub_00000001414A83A0(Value_1414A83A0* pValue) noexcept
{
    switch (pValue->nType)
    {
    case 4:
        if (pValue->nBits & 0x100)
            static_cast<IAllocator*>(sub_00000001414A7E10()->pData)->Free(pValue->pData);
        break;
    case 6:
    case 7:
    {
        sub_00000001414A9530_Scary* pMap = static_cast<sub_00000001414A9530_Scary*>(pValue->pData);
        if (pMap)
        {
            sub_00000001414A9490(pMap, pMap, pMap->pHead->pParent);
            sub_0000000140752EC0(pMap->pHead, 0x48);
            GetAllocator()->Free(pMap);
        }
        break;
    }
    }
    delete[] pValue->pEntries;
}
