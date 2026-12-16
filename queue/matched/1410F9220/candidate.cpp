struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct List_1410F9220
{
    char aPad[0x20];
    void** ppItems;                         // 0x20
    int nCount;                             // 0x28
};

struct Owner_1410F9220
{
    char aPad[0x90];
    CRITICAL_SECTION tLock;                 // 0x90
};

void sub_00000001410F8F90(Owner_1410F9220* pOwner, void* pItem); // 0x00000001410F8F90

// 0x00000001410F9220
void sub_00000001410F9220(Owner_1410F9220* pOwner, List_1410F9220* pList)
{
    EnterCriticalSection(&pOwner->tLock);
    void** p = pList->ppItems;
    void** pEnd = p + pList->nCount;
    for (; p != pEnd; ++p)
        sub_00000001410F8F90(pOwner, *p);
    LeaveCriticalSection(&pOwner->tLock);
}
