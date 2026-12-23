struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141A85EE8;   // 0x0000000141A85EE8
struct Control_140BBD210;
extern Control_140BBD210* g_0000000141A85EE0;   // 0x0000000141A85EE0
void* sub_0000000140BBD990(void* pTable, int nKind, int nId);   // 0x0000000140BBD990

// 0x000000014064AC70
void* sub_000000014064AC70(int nId)
{
    AcquireSRWLockExclusive(&g_0000000141A85EE8);
    void* pResult = sub_0000000140BBD990((void*)g_0000000141A85EE0, 1, nId);
    ReleaseSRWLockExclusive(&g_0000000141A85EE8);
    return pResult;
}
