struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct List_1410F91A0
{
    char aPad[0x20];
    void** ppItems;                         // 0x20
    int nCount;                             // 0x28
};

struct Message_0000000141229E60;
struct Owner_1410F8E40
{
    void Add(const Message_0000000141229E60& tMessage);   // 0x00000001410F8E40
    char aPad[0x90];
    CRITICAL_SECTION tLock;                 // 0x90
};


// 0x00000001410F91A0
void sub_00000001410F91A0(Owner_1410F8E40* pOwner, List_1410F91A0* pList)
{
    EnterCriticalSection(&pOwner->tLock);
    void** p = pList->ppItems;
    void** pEnd = p + pList->nCount;
    for (; p != pEnd; ++p)
        pOwner->Add(*(const Message_0000000141229E60*)(*p));
    LeaveCriticalSection(&pOwner->tLock);
}
