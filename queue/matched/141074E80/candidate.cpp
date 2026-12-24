struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct List_141074E80
{
    char aPad[0x20];
    void** ppItems;                         // 0x20
    int nCount;                             // 0x28
};

struct Owner_141074E80
{
    char aPad[0x90];
    CRITICAL_SECTION tLock;                 // 0x90
};

void sub_0000000141074BF0(Owner_141074E80* pOwner, void* pItem); // 0x0000000141074BF0

// 0x0000000141074E80
void sub_0000000141074E80(Owner_141074E80* pOwner, List_141074E80* pList)
{
    EnterCriticalSection(&pOwner->tLock);
    void** p = pList->ppItems;
    void** pEnd = p + pList->nCount;
    for (; p != pEnd; ++p)
        sub_0000000141074BF0(pOwner, *p);
    LeaveCriticalSection(&pOwner->tLock);
}
