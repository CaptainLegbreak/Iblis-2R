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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Manager_140615710;
extern Manager_140615710 g_0000000141F98560;   // 0x0000000141F98560
void sub_0000000140616180(void* pObject);   // 0x0000000140616180
struct Object_140615AC0;
void sub_0000000140615AC0(Object_140615AC0* pThis);   // 0x0000000140615AC0

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Object_00000001406485A0;
void sub_00000001406485A0(Object_00000001406485A0* pObject);   // 0x00000001406485A0

extern bool g_0000000141F99C71;   // 0x0000000141F99C71
extern char g_0000000141F99BA0[];   // 0x0000000141F99BA0
extern char g_0000000141F99AD0[];   // 0x0000000141F99AD0
extern long long g_0000000141F986C0;   // 0x0000000141F986C0
extern void* g_0000000141F986B0;   // 0x0000000141F986B0
extern char g_0000000141F98620[];   // 0x0000000141F98620
extern char g_0000000141F98600[];   // 0x0000000141F98600
extern char g_0000000141F985E0[];   // 0x0000000141F985E0
extern char g_0000000141F985C0[];   // 0x0000000141F985C0
extern char g_0000000141F985A0[];   // 0x0000000141F985A0
extern char g_0000000141F98580[];   // 0x0000000141F98580
extern char g_0000000141F98568[];   // 0x0000000141F98568

// 0x00000001415B5D90
void sub_00000001415B5D90()
{
    if (g_0000000141F99C71)
        sub_0000000140616180(&g_0000000141F98560);
    sub_0000000140615AC0((Object_140615AC0*)&g_0000000141F99BA0);
    sub_0000000140615AC0((Object_140615AC0*)&g_0000000141F99AD0);
    if (g_0000000141F986C0 >= 0)
    {
        void* pMemory = g_0000000141F986B0;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141F986B0 = nullptr;
    }
    Member_140079D20(reinterpret_cast<D2BucketTable*>(&g_0000000141F98620));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(&g_0000000141F98600));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(&g_0000000141F985E0));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(&g_0000000141F985C0));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(&g_0000000141F985A0));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(&g_0000000141F98580));
    sub_00000001406485A0(reinterpret_cast<Object_00000001406485A0*>(&g_0000000141F98568));
}
