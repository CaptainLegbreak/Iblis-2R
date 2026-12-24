#include <atomic>
#include <new>
#include <string.h>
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
struct UnknownFields_140C0E780
{
    void* pFields;                          // 0x00

    UnknownFields_140C0E780() : pFields(nullptr) {}
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) ~UnknownFields_140C0E780();   // 0x0000000140A7CCF0
};
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// The base of the generated protobuf messages.
struct MessageBase_140C0E780
{
    const void* pVtbl;                      // 0x00

    __forceinline MessageBase_140C0E780() : pVtbl(g_000000014176C5F0) {}
    __forceinline ~MessageBase_140C0E780() { pVtbl = g_000000014176C5F0; }
};
// An account's id: its number, the region it lives in and a limit.
struct Key_140C0E780 : MessageBase_140C0E780
{
    UnknownFields_140C0E780 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18
    unsigned int nKind;                     // 0x1C
    unsigned int nLimit;                    // 0x20

    __forceinline Key_140C0E780() : nCachedSize(0) { pVtbl = g_00000001417CBF80; memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Key_140C0E780() { pVtbl = g_00000001417CBF80; }
    void set_nId(unsigned int n) { nHasBits |= 1; nId = n; }
    void set_nKind(unsigned int n) { nHasBits |= 2; nKind = n; }
    void set_nLimit(unsigned int n) { nHasBits |= 4; nLimit = n; }
};
// A message with one number.
struct Account_140C0E780 : MessageBase_140C0E780
{
    UnknownFields_140C0E780 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    __forceinline Account_140C0E780() : nCachedSize(0), nId(0) { pVtbl = g_00000001417CBD98; memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Account_140C0E780() { pVtbl = g_00000001417CBD98; }
    void set_nId(unsigned int n) { nHasBits |= 1; nId = n; }
};
// A value that may be missing.
template <typename T>
struct Optional_140C0E780
{
    T tValue;                               // 0x00
    bool bHasValue;                         // sizeof(T)

    Optional_140C0E780(const Optional_140C0E780& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) T(tOther.tValue);
    }
    Optional_140C0E780& Move(Optional_140C0E780&& tOther)
    {
        if (tOther.bHasValue && bHasValue)
            tValue = tOther.tValue;
        else if (tOther.bHasValue)
        {
            new (&tValue) T(tOther.tValue);
            bHasValue = true;
        }
        else if (bHasValue)
            bHasValue = false;
        return *this;
    }
    Optional_140C0E780& operator=(const Optional_140C0E780& tOther) { return Move(Optional_140C0E780(tOther)); }
};
struct Record_140C0B2C0
{
    char unk0x00[0x70];
    Optional_140C0E780<unsigned long long> tValue70;   // 0x70

    ~Record_140C0B2C0();   // 0x0000000140C0B2C0
};
struct Optional_140C516A0
{
    alignas(16) char tValue[0xDA8];         // 0x000
    bool bHasValue;                         // 0xDA8

    Optional_140C516A0() : bHasValue(false) {}
    ~Optional_140C516A0()
    {
        if (bHasValue)
            ((Record_140C0B2C0*)tValue)->~Record_140C0B2C0();
        bHasValue = false;
    }
};
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) bool sub_0000000140C44300(Guard_140C44300* pGuard, Lock_140C44300* pLock);   // 0x0000000140C44300
struct Owner_140C46460;
struct Key_140C46460;
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) bool sub_0000000140C4AEA0(Owner_140C46460* pOwner, Key_140C46460* pKey, long long* pIndex, void* pUnused, void* pContext);   // 0x0000000140C4AEA0
struct Entry_140C0E780
{
    char unk0x00[0x48];
    unsigned int nAccount;                  // 0x48
    char unk0x4C[0x04];
    bool bHasAccount;                       // 0x50
    char unk0x51[0x3F];
    bool bValid;                            // 0x90
    char unk0x91[0x07];
};
struct Store_140C0E780
{
    char unk0x00000[0x1E188];
    Entry_140C0E780* pEntries;              // 0x1E188

    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) Optional_140C516A0 sub_0000000140C462C0(const Key_140C0E780* pKey, Guard_140C44300* pGuard);   // 0x0000000140C462C0

    // Finds the entry of a number, under the caller's lock.
    __forceinline bool Find(unsigned int nId, long long* pIndex, Guard_140C44300* pGuard)
    {
        Key_140C0E780 tKey;
        tKey.set_nId(nId);
        tKey.set_nLimit(100);
        tKey.set_nKind(0x4F5349);
        return sub_0000000140C4AEA0((Owner_140C46460*)this, (Key_140C46460*)&tKey, pIndex, nullptr, pGuard);
    }
    // Gets the account that a number belongs to (0x0000000140C46460 is its own copy).
    __forceinline bool GetAccount(unsigned int nId, Account_140C0E780* pAccount, Guard_140C44300* pGuard)
    {
        sub_0000000140C44300(pGuard, (Lock_140C44300*)this);
        long long nIndex;
        if (Find(nId, &nIndex, pGuard))
        {
            const Entry_140C0E780* pEntry = &pEntries[nIndex];
            if (pEntry->bValid && pEntry->bHasAccount)
            {
                pAccount->set_nId(pEntry->nAccount);
                return true;
            }
        }
        return false;
    }
};
struct Session_140C0E780
{
    char unk0x000000[0xA8];
    unsigned int nRegion;                   // 0x0000A8
    char unk0x0000AC[0xF0 - 0xAC];
    Store_140C0E780 tStore;                 // 0x0000F0
    char unk0x01E280[0x50819C - 0xF0 - sizeof(Store_140C0E780)];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140C0E780
{
    char unk0x0000[0x2AF8];
    Session_140C0E780* pSession;            // 0x2AF8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Finds the account that a number belongs to, and the presence of the number's own record when it has one.
// 0x0000000140C0E780
bool sub_0000000140C0E780(AccountStorage_140C0E780* pThis, unsigned long long nId, unsigned long long* pAccount, Optional_140C0E780<unsigned long long>* pPresence)
{
    bool bFound = false;
    if (pThis->IsReady())
    {
        Key_140C0E780 tKey;
        tKey.set_nId((unsigned int)nId);
        tKey.set_nKind(pThis->pSession->nRegion);
        tKey.set_nLimit(100);
        Account_140C0E780 tAccount;
        Guard_140C44300 tGuard(0);
        if (pThis->pSession->tStore.GetAccount((unsigned int)nId, &tAccount, &tGuard))
        {
            tGuard.Unlock();
            *pAccount = tAccount.nId;
            bFound = true;
            Guard_140C44300 tRecordGuard(0);
            Optional_140C516A0 tRecord = pThis->pSession->tStore.sub_0000000140C462C0(&tKey, &tRecordGuard);
            if (tRecord.bHasValue)
            {
                tRecordGuard.Unlock();
                *pPresence = ((const Record_140C0B2C0*)tRecord.tValue)->tValue70;
            }
        }
    }
    return bFound;
}
