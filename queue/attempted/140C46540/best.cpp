extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) int ReleaseSemaphore(void* hSemaphore, long nCount, long* pPrevious);

// Lets many readers in at a time: the first one takes the semaphore, the last one gives it back.
struct ReadLock_140C46540
{
    _RTL_SRWLOCK tLock;                     // 0x00
    unsigned long long nReaders;            // 0x08
    void* hSemaphore;                       // 0x10

    void Enter()
    {
        AcquireSRWLockExclusive(&tLock);
        ++nReaders;
        if (nReaders == 1)
            WaitForSingleObject(hSemaphore, 0xFFFFFFFF);
        ReleaseSRWLockExclusive(&tLock);
    }
    void Leave()
    {
        AcquireSRWLockExclusive(&tLock);
        if (--nReaders == 0)
            ReleaseSemaphore(hSemaphore, 1, nullptr);
        ReleaseSRWLockExclusive(&tLock);
    }
};

struct Text_140C46540
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

inline bool Same(const Text_140C46540& tRight, const Text_140C46540& tLeft)
{
    unsigned long long nCount = tRight.nSize < tLeft.nSize ? tRight.nSize : tLeft.nSize;
    if (nCount && memcmp(tLeft.pData, tRight.pData, nCount))
        return false;
    return (int)tLeft.nSize == (int)tRight.nSize;
}

struct Entry_140C46540
{
    int nId;                                // 0x000
    char aUnk004[0x10 - 0x04];
    Text_140C46540 tName;                   // 0x010
    char aUnk020[0x60 - 0x20];
    bool bUsed;                             // 0x060
    char aUnk061[0x228 - 0x61];
};

struct Result_140C46540
{
    char aUnk00[0x10];
    unsigned int nFlags;                    // 0x10
    int n14;                                // 0x14
    int nId;                                // 0x18

    void SetId(int n) { nFlags |= 1; nId = n; }
};

struct Table_140C46540
{
    ReadLock_140C46540 tLock;               // 0x000000
    Entry_140C46540* pEntries;              // 0x000018
    char aUnk20[0x4F97B8 - 0x20];
    unsigned long long* pOrder;             // 0x4F97B8

    unsigned long long Order(unsigned long long i) const { return pOrder[i]; }

    __forceinline bool Look(const Text_140C46540& tName, Result_140C46540* pResult);
    bool Find(const Text_140C46540& tName, Result_140C46540* pResult);
};

bool sub_0000000140C49990(Table_140C46540* pTable, const Text_140C46540* pName, unsigned long long* pFirst, unsigned long long* pLast);   // 0x0000000140C49990

struct Reading_140C46540
{
    ReadLock_140C46540& tLock;
    Reading_140C46540(ReadLock_140C46540& t) : tLock(t) { tLock.Enter(); }
    ~Reading_140C46540() { tLock.Leave(); }
};

// Looks a name up among the entries of its range; its id goes to the result.
// 0x0000000140C46540
bool Table_140C46540::Find(const Text_140C46540& tName, Result_140C46540* pResult)
{
    Reading_140C46540 tReading(tLock);
    bool bFound = false;
    {
        unsigned long long nFirst;
        unsigned long long nLast;
        if (sub_0000000140C49990(this, &tName, &nFirst, &nLast))
        {
            
            for (unsigned long long& i = nFirst; i <= nLast; ++i)
            {
                const unsigned long long nEntry = Order(i);
                if (pEntries[nEntry].bUsed && Same(tName, pEntries[nEntry].tName))
                {
                    pResult->SetId(pEntries[nEntry].nId);
                    bFound = true;
                    break;
                }
            }
        }
    }
    return bFound;
}
