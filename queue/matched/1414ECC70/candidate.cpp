struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Guarded
{
    char aPadding[0x28];
    char aLock[0x48];
    void** ppValue;
};

// 0x00000001414ECC70
void* sub_00000001414ECC70(Guarded* pGuarded)
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)pGuarded->aLock);
    void* pValue = *pGuarded->ppValue;
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)pGuarded->aLock);
    return pValue;
}
