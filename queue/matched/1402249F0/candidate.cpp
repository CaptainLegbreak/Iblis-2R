struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Object;
void sub_0000000140B4DDE0(void* pSet, char* pItem);   // 0x0000000140B4DDE0

extern _RTL_SRWLOCK g_0000000141D25E58;   // 0x0000000141D25E58
extern sub_0000000140B4D810_Object g_0000000141D25DC0;   // 0x0000000141D25DC0
extern _RTL_SRWLOCK g_0000000141D25DB8;   // 0x0000000141D25DB8
extern sub_0000000140B4D810_Object g_0000000141D25D20;   // 0x0000000141D25D20

struct Object_1402249F0
{
    char unk0x000[0x388];
    char* p388;                             // 0x388
};

// Removes the object's +0x388 item and then the object itself from the two locked registries.
// 0x00000001402249F0
void sub_00000001402249F0(Object_1402249F0* pThis)
{
    char* pItem = pThis->p388;
    if (pItem)
    {
        AcquireSRWLockExclusive(&g_0000000141D25E58);
        sub_0000000140B4DDE0(&g_0000000141D25DC0, pItem);
        ReleaseSRWLockExclusive(&g_0000000141D25E58);
    }
    AcquireSRWLockExclusive(&g_0000000141D25DB8);
    sub_0000000140B4DDE0(&g_0000000141D25D20, reinterpret_cast<char*>(pThis));
    ReleaseSRWLockExclusive(&g_0000000141D25DB8);
}
