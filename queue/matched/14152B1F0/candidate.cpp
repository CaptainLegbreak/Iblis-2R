struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x000000014154EA40
struct List_1405DF770;
void sub_00000001405DF770(List_1405DF770* pThis);   // 0x00000001405DF770
void Member_14006EFD0(void* pObject);   // 0x0000000140077120
// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters
struct Table_14074B780;
void sub_000000014074B780(Table_14074B780* pTable);   // 0x000000014074B780
extern sub_0000000140B4D810_Object g_0000000141F785E0;   // 0x0000000141F785E0
extern CRITICAL_SECTION g_0000000141F78560;   // 0x0000000141F78560
extern List_1405DF770 g_0000000141F785B8;   // 0x0000000141F785B8
extern char g_0000000141F78598[];   // 0x0000000141F78598
extern Table_14074B780 g_0000000141F78540;   // 0x0000000141F78540

// At-exit destructor of a global: its members in reverse order.
// 0x000000014152B1F0
void sub_000000014152B1F0()
{
    g_0000000141F785E0.nState = 0;
    sub_0000000140B4D8E0(&g_0000000141F785E0);
    if (g_0000000141F785E0.pMemory != nullptr)
    {
        g_0000000141F785E0.pAllocator->Free(g_0000000141F785E0.pMemory);
        g_0000000141F785E0.pMemory = nullptr;
    }
    g_0000000141F785E0.nCount = 0;
    DeleteCriticalSection(&g_0000000141F78560);
    sub_00000001405DF770(&g_0000000141F785B8);
    Member_14006EFD0(g_0000000141F78598);
    sub_000000014074B780(&g_0000000141F78540);
}
