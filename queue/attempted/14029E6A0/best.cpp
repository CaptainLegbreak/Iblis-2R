struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

void sub_000000014075F1C0();   // 0x000000014075F1C0
extern char g_0000000141C1BEE0[];   // 0x0000000141C1BEE0

typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct List_14029E6A0
{
    void* pBegin;
    void* pEnd;

    List_14029E6A0() : pBegin(nullptr), pEnd(nullptr) {}
};

struct Data_14029E6A0
{
    void* aFirst[4];                    // 0x00
    List_14029E6A0 tList;               // 0x20
    void* aMiddle[2] = {};              // 0x30
    int nCount = 0;                     // 0x40
    List_14029E6A0 tTail;               // 0x48
    void* pUnused;                      // 0x58
};

struct Owner_14029E6A0
{
    char unk0x00[0xA8];
    Data_14029E6A0* pData;  // 0xA8
};

// 0x000000014029E6A0
void sub_000000014029E6A0(Owner_14029E6A0* pOwner)
{
    sub_000000014075F1C0();
    void* pMemory = ((D2AllocatorStrc*)g_0000000141C1BEE0)->Alloc(0x60, 0x10);
    pOwner->pData = new (pMemory) Data_14029E6A0();
}
