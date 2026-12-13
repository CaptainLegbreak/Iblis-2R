struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Queue_1410EF300
{
    char pad00[0xD8];                       // 0x00
    unsigned long long nCount;              // 0xD8
};

struct Owner_1410EF300
{
    char pad00[0x70];                       // 0x00
    CRITICAL_SECTION tLock;                 // 0x70
    Queue_1410EF300* pQueue;                // 0x98
};

void sub_0000000141137950(Queue_1410EF300* pQueue);   // 0x0000000141137950

// 0x00000001410EF300
void sub_00000001410EF300(Owner_1410EF300* pOwner)
{
    if (pOwner->pQueue->nCount > 0)
    {
        EnterCriticalSection(&pOwner->tLock);
        sub_0000000141137950(pOwner->pQueue);
        LeaveCriticalSection(&pOwner->tLock);
    }
}
