struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141996CE8;   // 0x0000000141996CE8
struct Control_140B431C0;
extern Control_140B431C0* g_0000000141996CE0;   // 0x0000000141996CE0
void* sub_0000000140B43680(void* pTable, int nKind, int nId);   // 0x0000000140B43680

// 0x00000001405DB4C0
void* sub_00000001405DB4C0(int nId)
{
    AcquireSRWLockExclusive(&g_0000000141996CE8);
    void* pResult = sub_0000000140B43680((void*)g_0000000141996CE0, 1, nId);
    ReleaseSRWLockExclusive(&g_0000000141996CE8);
    return pResult;
}
