struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Manager_140B36E40
{
    char pad000[0xA10];
    char tEntries[0x98];                    // 0xA10
    _RTL_SRWLOCK tLock;                     // 0xAA8
};

struct Entry_140B36E40
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Manager_140B36E40* pManager;            // 0x10
};

struct ExclusiveLock_140B36E40
{
    _RTL_SRWLOCK* pLock;
    explicit ExclusiveLock_140B36E40(_RTL_SRWLOCK* pTarget) : pLock(pTarget) { AcquireSRWLockExclusive(pLock); }
    ~ExclusiveLock_140B36E40() { ReleaseSRWLockExclusive(pLock); }
};

void sub_0000000140B37140(Entry_140B36E40* pEntry);   // 0x0000000140B37140
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

// Prepares the entry, then hands it to its manager's list under the manager's lock.
// 0x0000000140B36E40
void sub_0000000140B36E40(Entry_140B36E40* pEntry)
{
    sub_0000000140B37140(pEntry);
    Manager_140B36E40* pManager = pEntry->pManager;
    ExclusiveLock_140B36E40 tGuard(&pManager->tLock);
    sub_0000000140BC8180(pManager->tEntries, (char*)pEntry);
}
