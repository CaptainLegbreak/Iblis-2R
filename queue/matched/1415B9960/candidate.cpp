struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DCA58
struct List_14064F090;
void sub_000000014064F090(List_14064F090* pThis);   // 0x000000014064F090
void Member_140079D20(void* pObject);   // 0x0000000140085E30
// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters
struct Table_1407BB5A0;
void sub_00000001407BB5A0(Table_1407BB5A0* pTable);   // 0x00000001407BB5A0
extern sub_0000000140BC7BB0_Object g_0000000142067BD0;   // 0x0000000142067BD0
extern CRITICAL_SECTION g_0000000142067B50;   // 0x0000000142067B50
extern char g_0000000142067BA8[];   // 0x0000000142067BA8
extern char g_0000000142067B88[];   // 0x0000000142067B88
extern char g_0000000142067B30[];   // 0x0000000142067B30

// At-exit destructor of a global: its members in reverse order.
// 0x00000001415B9960
void sub_00000001415B9960()
{
    g_0000000142067BD0.nState = 0;
    sub_0000000140BC7C80(&g_0000000142067BD0);
    if (g_0000000142067BD0.pMemory != nullptr)
    {
        g_0000000142067BD0.pAllocator->Free(g_0000000142067BD0.pMemory);
        g_0000000142067BD0.pMemory = nullptr;
    }
    g_0000000142067BD0.nCount = 0;
    DeleteCriticalSection(&g_0000000142067B50);
    sub_000000014064F090((List_14064F090*)g_0000000142067BA8);
    Member_140079D20(g_0000000142067B88);
    sub_00000001407BB5A0((Table_1407BB5A0*)g_0000000142067B30);
}
