struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Link_140B34810
{
    Link_140B34810* pNext;                  // 0x00
    Link_140B34810* pPrev;                  // 0x08

    bool IsLinked() const { return pNext != this || pPrev != this; }
    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

struct Item_140B34810
{
    char _unk0x00[0x80];
    Link_140B34810 tLink;                   // 0x80
};

struct Manager_140B34810
{
    char _unk0x00[0x48];
    char tList[0x98];                       // 0x48
    CRITICAL_SECTION tLock;                 // 0xe0
};

struct LockGuard_140B34810
{
    CRITICAL_SECTION* pSection;

    explicit LockGuard_140B34810(CRITICAL_SECTION* pIn) : pSection(pIn) { EnterCriticalSection(pSection); }
    ~LockGuard_140B34810() { LeaveCriticalSection(pSection); }
};

// Under the manager's lock, unlinks the item from whatever list holds it and hands it to the manager's list;
// returns false when the item was not linked.
// 0x0000000140B34810
bool sub_0000000140B34810(Manager_140B34810* pManager, Item_140B34810* pItem)
{
    if (!pItem)
        return false;
    LockGuard_140B34810 tGuard(&pManager->tLock);
    if (!pItem->tLink.IsLinked())
        return false;
    pItem->tLink.Unlink();
    sub_0000000140BC8180(pManager->tList, reinterpret_cast<char*>(pItem));
    return true;
}
