struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC8180(void* pSet, char* pItem);   // 0x0000000140BC8180

extern _RTL_SRWLOCK g_0000000141E150D8;   // 0x0000000141E150D8
extern sub_0000000140BC7BB0_Object g_0000000141E15040;   // 0x0000000141E15040
extern _RTL_SRWLOCK g_0000000141E15038;   // 0x0000000141E15038
extern sub_0000000140BC7BB0_Object g_0000000141E14FA0;   // 0x0000000141E14FA0

struct Object_14026B870
{
    char unk0x000[0x388];
    char* p388;                             // 0x388
};

// Removes the object's +0x388 item and then the object itself from the two locked registries.
// 0x000000014026B870
void sub_000000014026B870(Object_14026B870* pThis)
{
    char* pItem = pThis->p388;
    if (pItem)
    {
        AcquireSRWLockExclusive(&g_0000000141E150D8);
        sub_0000000140BC8180(&g_0000000141E15040, pItem);
        ReleaseSRWLockExclusive(&g_0000000141E150D8);
    }
    AcquireSRWLockExclusive(&g_0000000141E15038);
    sub_0000000140BC8180(&g_0000000141E14FA0, reinterpret_cast<char*>(pThis));
    ReleaseSRWLockExclusive(&g_0000000141E15038);
}
