struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct List_141074E00
{
    char aPad[0x20];
    void** ppItems;                         // 0x20
    int nCount;                             // 0x28
};

struct Message_00000001411A55F0;
struct Owner_141074AA0
{
    void Add(const Message_00000001411A55F0& tMessage);   // 0x0000000141074AA0
    char aPad[0x90];
    CRITICAL_SECTION tLock;                 // 0x90
};


// 0x0000000141074E00
void sub_0000000141074E00(Owner_141074AA0* pOwner, List_141074E00* pList)
{
    EnterCriticalSection(&pOwner->tLock);
    void** p = pList->ppItems;
    void** pEnd = p + pList->nCount;
    for (; p != pEnd; ++p)
        pOwner->Add(*(const Message_00000001411A55F0*)(*p));
    LeaveCriticalSection(&pOwner->tLock);
}
