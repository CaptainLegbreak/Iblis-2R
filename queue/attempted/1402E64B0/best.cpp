struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct List_1402E64B0
{
    void* pBegin;
    void* pEnd;

    List_1402E64B0() : pBegin(nullptr), pEnd(nullptr) {}
};

struct Data_1402E64B0
{
    void* aFirst[4];                    // 0x00
    List_1402E64B0 tList;               // 0x20
    void* aMiddle[2] = {};              // 0x30
    int nCount = 0;                     // 0x40
    List_1402E64B0 tTail;               // 0x48
    void* pUnused;                      // 0x58
};

struct Owner_1402E64B0
{
    char unk0x00[0xA8];
    Data_1402E64B0* pData;  // 0xA8
};

// 0x00000001402E64B0
void sub_00000001402E64B0(Owner_1402E64B0* pOwner)
{
    sub_00000001407D0100();
    void* pMemory = ((D2AllocatorStrc*)g_0000000141D0B100)->Alloc(0x60, 0x10);
    pOwner->pData = new (pMemory) Data_1402E64B0();
}
