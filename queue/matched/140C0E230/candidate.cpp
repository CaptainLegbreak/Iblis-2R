#include <atomic>
#include <new>
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Lock_140C44300
{
    void* pLock;                            // 0x00
    unsigned long long nReaders;            // 0x08
    void* hSemaphore;                       // 0x10

    void UnlockReader()
    {
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)this);
        if (--nReaders == 0)
            ReleaseSemaphore(hSemaphore, 1, nullptr);
        ReleaseSRWLockExclusive((_RTL_SRWLOCK*)this);
    }
    void UnlockWriter() { ReleaseSemaphore(hSemaphore, 1, nullptr); }
};
struct ReadHold_140C44300
{
    Lock_140C44300* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    ReadHold_140C44300() : pLock(nullptr), bOwns(false) {}
    ~ReadHold_140C44300()
    {
        if (bOwns)
            pLock->UnlockReader();
    }
};
struct WriteHold_140C44300
{
    Lock_140C44300* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    WriteHold_140C44300() : pLock(nullptr), bOwns(false) {}
    ~WriteHold_140C44300()
    {
        if (bOwns)
            pLock->UnlockWriter();
    }
};
// Holds the lock of a store for one lookup.
struct Guard_140C44300
{
    ReadHold_140C44300 tReader;             // 0x00
    WriteHold_140C44300 tWriter;            // 0x10
    unsigned int nKind;                     // 0x20
    unsigned int nMode;                     // 0x24
    bool bDirty;                            // 0x28

    Guard_140C44300(unsigned int nLockKind) : nKind(nLockKind), nMode(2), bDirty(false) {}

    // Lets go of the lock that was taken for the lookup.
    void Unlock()
    {
        if (nMode == 0)
        {
            if (bDirty)
            {
                tReader.pLock->UnlockReader();
                tReader.bOwns = false;
            }
        }
        else if (nMode == 1)
        {
            if (bDirty)
            {
                tWriter.pLock->UnlockWriter();
                tWriter.bOwns = false;
            }
        }
    }
};
struct Object_140C0FAB0
{
    char unk0x000[0xDA8];

    Object_140C0FAB0(Object_140C0FAB0&& tOther);   // 0x0000000140C0FAB0
};
struct Record_140C0B2C0
{
    ~Record_140C0B2C0();   // 0x0000000140C0B2C0
};
// A record that may be missing.
struct Optional_140C516A0
{
    alignas(16) char tValue[0xDA8];         // 0x000
    bool bHasValue;                         // 0xDA8

    Optional_140C516A0() : bHasValue(false) {}
    Optional_140C516A0(Optional_140C516A0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (tValue) Object_140C0FAB0(static_cast<Object_140C0FAB0&&>(*(Object_140C0FAB0*)tOther.tValue));
    }
    ~Optional_140C516A0()
    {
        if (bHasValue)
            ((Record_140C0B2C0*)tValue)->~Record_140C0B2C0();
        bHasValue = false;
    }
};
struct Request_140C0E230;
struct Text_140C0E230;
struct Array_140C0A610;
void sub_0000000140C0A610(Array_140C0A610* pArray);   // 0x0000000140C0A610
// The accounts that a name stands for.
struct Infos_140C0E230
{
    Request_140C0E230* pData;                          // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Infos_140C0E230() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Infos_140C0E230() { sub_0000000140C0A610((Array_140C0A610*)this); }
};
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct Store_140C0E230
{
    int sub_0000000140C490F0(const Text_140C0E230* pName, Infos_140C0E230* pInfos);   // 0x0000000140C490F0
    // iblis: differs this caller tests the result, which the other caller leaves alone
    Optional_140C516A0 sub_0000000140C462C0(const Request_140C0E230* pRequest, Guard_140C44300* pGuard);   // 0x0000000140C462C0
};
struct Session_140C0E230
{
    char unk0x000000[0xF0];
    Store_140C0E230 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140C0E230
{
    char unk0x0000[0x2AF8];
    Session_140C0E230* pSession;            // 0x2AF8

    Optional_140C516A0 sub_0000000140C0E230(const Text_140C0E230* pBattleTag);

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Gets the record of the account that a full BattleTag stands for, when there is one.
// 0x0000000140C0E230
Optional_140C516A0 AccountStorage_140C0E230::sub_0000000140C0E230(const Text_140C0E230* pBattleTag)
{
    if (IsReady())
    {
        Infos_140C0E230 tInfos;
        const int nResult = pSession->tStore.sub_0000000140C490F0(pBattleTag, &tInfos);
        if (tInfos.nCount == 1)
        {
            Guard_140C44300 tGuard(0);
            Optional_140C516A0 tRecord = pSession->tStore.sub_0000000140C462C0(tInfos.pData, &tGuard);
            if (tRecord.bHasValue)
                return tRecord;
        }
        else
        {
            if (nResult != 2)
                sub_0000000140BD1C10("\"AccountStorage\"", 4, "<>", 0, "Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag.");
            else
                sub_0000000140BD1C10("\"AccountStorage\"", 4, "<>", 0, "Ambiguous BattleTag!?!  This should be impossible.");
        }
    }
    return Optional_140C516A0();
}
