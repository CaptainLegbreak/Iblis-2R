// Global teardown routine: destroys the manager, two container globals, frees a heap pointer, destroys the
// bucket tables in reverse order, and destroys the final member.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Manager_1405A6720;
extern Manager_1405A6720 g_0000000141EA9150;   // 0x0000000141EA9150
void sub_00000001405A7190(void* pObject);   // 0x00000001405A7190
struct Object_1405A6AD0;
void sub_00000001405A6AD0(Object_1405A6AD0* pThis);   // 0x00000001405A6AD0

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Object_00000001405D8BF0;
void sub_00000001405D8BF0(Object_00000001405D8BF0* pObject);   // 0x00000001405D8BF0

extern bool g_0000000141EAA861;   // 0x0000000141EAA861
extern Object_1405A6AD0 g_0000000141EAA790;   // 0x0000000141EAA790
extern Object_1405A6AD0 g_0000000141EAA6C0;   // 0x0000000141EAA6C0
extern long long g_0000000141EA92B0;   // 0x0000000141EA92B0
extern void* g_0000000141EA92A0;   // 0x0000000141EA92A0
extern D2BucketTable g_0000000141EA9210;   // 0x0000000141EA9210
extern D2BucketTable g_0000000141EA91F0;   // 0x0000000141EA91F0
extern D2BucketTable g_0000000141EA91D0;   // 0x0000000141EA91D0
extern D2BucketTable g_0000000141EA91B0;   // 0x0000000141EA91B0
extern D2BucketTable g_0000000141EA9190;   // 0x0000000141EA9190
extern D2BucketTable g_0000000141EA9170;   // 0x0000000141EA9170
extern Object_00000001405D8BF0 g_0000000141EA9158;   // 0x0000000141EA9158

// 0x0000000141527610
void sub_0000000141527610()
{
    if (g_0000000141EAA861)
        sub_00000001405A7190(&g_0000000141EA9150);
    sub_00000001405A6AD0(&g_0000000141EAA790);
    sub_00000001405A6AD0(&g_0000000141EAA6C0);
    if (g_0000000141EA92B0 >= 0)
    {
        void* pMemory = g_0000000141EA92A0;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141EA92A0 = nullptr;
    }
    Member_14006EFD0(&g_0000000141EA9210);
    Member_14006EFD0(&g_0000000141EA91F0);
    Member_14006EFD0(&g_0000000141EA91D0);
    Member_14006EFD0(&g_0000000141EA91B0);
    Member_14006EFD0(&g_0000000141EA9190);
    Member_14006EFD0(&g_0000000141EA9170);
    sub_00000001405D8BF0(&g_0000000141EA9158);
}
