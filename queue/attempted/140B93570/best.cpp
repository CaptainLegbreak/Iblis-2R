#include <atomic>
#include <new>
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Lock_140BC8ED0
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
struct ReadHold_140BC8ED0
{
    Lock_140BC8ED0* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    ReadHold_140BC8ED0() : pLock(nullptr), bOwns(false) {}
    ~ReadHold_140BC8ED0()
    {
        if (bOwns)
            pLock->UnlockReader();
    }
};
struct WriteHold_140BC8ED0
{
    Lock_140BC8ED0* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    WriteHold_140BC8ED0() : pLock(nullptr), bOwns(false) {}
    ~WriteHold_140BC8ED0()
    {
        if (bOwns)
            pLock->UnlockWriter();
    }
};
// Holds the lock of a store for one lookup.
struct Guard_140BC8ED0
{
    ReadHold_140BC8ED0 tReader;             // 0x00
    WriteHold_140BC8ED0 tWriter;            // 0x10
    unsigned int nKind;                     // 0x20
    unsigned int nMode;                     // 0x24
    bool bDirty;                            // 0x28

    Guard_140BC8ED0(unsigned int nLockKind) : nKind(nLockKind), nMode(2), bDirty(false) {}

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
struct Object_140B94DF0
{
    char unk0x000[0xDA8];

    Object_140B94DF0(Object_140B94DF0&& tOther);   // 0x0000000140B94DF0
};
struct Record_140B905F0
{
    ~Record_140B905F0();   // 0x0000000140B905F0
};
// A record that may be missing.
struct Optional_140BD6260
{
    alignas(16) char tValue[0xDA8];         // 0x000
    bool bHasValue;                         // 0xDA8

    Optional_140BD6260() : bHasValue(false) {}
    Optional_140BD6260(Optional_140BD6260&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (tValue) Object_140B94DF0(static_cast<Object_140B94DF0&&>(*(Object_140B94DF0*)tOther.tValue));
    }
    ~Optional_140BD6260()
    {
        if (bHasValue)
            ((Record_140B905F0*)tValue)->~Record_140B905F0();
        bHasValue = false;
    }
};
struct Request_140B93570;
struct Text_140B93570;
struct Array_140B8F940;
void sub_0000000140B8F940(Array_140B8F940* pArray);   // 0x0000000140B8F940
// The accounts that a name stands for.
struct Infos_140B93570
{
    Request_140B93570* pData;                          // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Infos_140B93570() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Infos_140B93570() { sub_0000000140B8F940((Array_140B8F940*)this); }
};
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Store_140B93570
{
    int sub_0000000140BCDCC0(const Text_140B93570* pName, Infos_140B93570* pInfos);   // 0x0000000140BCDCC0
    // iblis: differs this caller tests the result, which the other caller leaves alone
    Optional_140BD6260 sub_0000000140BCAE90(const Request_140B93570* pRequest, Guard_140BC8ED0* pGuard);   // 0x0000000140BCAE90
};
struct Session_140B93570
{
    char unk0x000000[0xF0];
    Store_140B93570 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140B93570
{
    char unk0x0000[0x2AF8];
    Session_140B93570* pSession;            // 0x2AF8

    Optional_140BD6260 sub_0000000140B93570(const Text_140B93570* pBattleTag);

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Gets the record of the account that a full BattleTag stands for, when there is one.
// 0x0000000140B93570
Optional_140BD6260 AccountStorage_140B93570::sub_0000000140B93570(const Text_140B93570* pBattleTag)
{
    if (IsReady())
    {
        Infos_140B93570 tInfos;
        const int nResult = pSession->tStore.sub_0000000140BCDCC0(pBattleTag, &tInfos);
        if (tInfos.nCount == 1)
        {
            Guard_140BC8ED0 tGuard(0);
            Optional_140BD6260 tRecord = pSession->tStore.sub_0000000140BCAE90(tInfos.pData, &tGuard);
            if (tRecord.bHasValue)
                return tRecord;
        }
        else
        {
            if (nResult != 2)
                sub_0000000140B57020("\"AccountStorage\"", 4, "<>", 0, "Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag.");
            else
                sub_0000000140B57020("\"AccountStorage\"", 4, "<>", 0, "Ambiguous BattleTag!?!  This should be impossible.");
        }
    }
    return Optional_140BD6260();
}
