struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Queue_14106B020
{
    char pad00[0xD8];                       // 0x00
    unsigned long long nCount;              // 0xD8
};

struct Owner_14106B020
{
    char pad00[0x70];                       // 0x00
    CRITICAL_SECTION tLock;                 // 0x70
    Queue_14106B020* pQueue;                // 0x98
};

void sub_00000001410B3310(Queue_14106B020* pQueue);   // 0x00000001410B3310

// 0x000000014106B020
void sub_000000014106B020(Owner_14106B020* pOwner)
{
    if (pOwner->pQueue->nCount > 0)
    {
        EnterCriticalSection(&pOwner->tLock);
        sub_00000001410B3310(pOwner->pQueue);
        LeaveCriticalSection(&pOwner->tLock);
    }
}
