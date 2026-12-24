typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct Lock_1412A3080
{
    CRITICAL_SECTION tSection;
};

struct Holder_00000001412A3100
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
};

Lock_1412A3080* sub_00000001412A3080();   // 0x00000001412A3080
Holder_00000001412A3100* sub_00000001412A3100();   // 0x00000001412A3100

// Removes the entry from the shared list under its lock, searching from the back.
// 0x00000001412A3F20
void sub_00000001412A3F20(void* pEntry)
{
    Lock_1412A3080* pLock = sub_00000001412A3080();
    EnterCriticalSection(&pLock->tSection);
    Holder_00000001412A3100* pList = sub_00000001412A3100();
    if (pList->pData[pList->nCount - 1] != pEntry)
    {
        for (void** pIt = pList->pData + pList->nCount; pIt != pList->pData; --pIt)
        {
            if (pIt[-1] == pEntry)
            {
                // the image calls memcpy here although the ranges overlap; its memcpy copies overlapping ranges safely
                memcpy(pIt - 1, pIt, (pList->pData + pList->nCount - pIt) * sizeof(void*));
                --pList->nCount;
                break;
            }
        }
    }
    else
    {
        --pList->nCount;
    }
    LeaveCriticalSection(&pLock->tSection);
}
