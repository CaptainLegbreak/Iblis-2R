struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Link_140ABA850
{
    Link_140ABA850* pNext;                  // 0x00
    Link_140ABA850* pPrev;                  // 0x08

    bool IsLinked() const { return pNext != this || pPrev != this; }
    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct Item_140ABA850
{
    char _unk0x00[0x80];
    Link_140ABA850 tLink;                   // 0x80
};

struct Manager_140ABA850
{
    char _unk0x00[0x48];
    char tList[0x98];                       // 0x48
    CRITICAL_SECTION tLock;                 // 0xe0
};

struct LockGuard_140ABA850
{
    CRITICAL_SECTION* pSection;

    explicit LockGuard_140ABA850(CRITICAL_SECTION* pIn) : pSection(pIn) { EnterCriticalSection(pSection); }
    ~LockGuard_140ABA850() { LeaveCriticalSection(pSection); }
};

// Under the manager's lock, unlinks the item from whatever list holds it and hands it to the manager's list;
// returns false when the item was not linked.
// 0x0000000140ABA850
bool sub_0000000140ABA850(Manager_140ABA850* pManager, Item_140ABA850* pItem)
{
    if (!pItem)
        return false;
    LockGuard_140ABA850 tGuard(&pManager->tLock);
    if (!pItem->tLink.IsLinked())
        return false;
    pItem->tLink.Unlink();
    sub_0000000140B4DDE0(pManager->tList, reinterpret_cast<char*>(pItem));
    return true;
}
