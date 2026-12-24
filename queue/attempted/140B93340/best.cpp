#include <atomic>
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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140B93340
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140B93340() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { aBuffer[0] = 0; }
    ~String_140B93340()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Request_140B93340;
struct Text_140B93340;
struct Array_140B8F940;
void sub_0000000140B8F940(Array_140B8F940* pArray);   // 0x0000000140B8F940
// The accounts that a name stands for.
struct Infos_140B93340
{
    Request_140B93340* pData;                          // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Infos_140B93340() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Infos_140B93340() { sub_0000000140B8F940((Array_140B8F940*)this); }
};
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Store_140B93340
{
    int sub_0000000140BCDCC0(const Text_140B93340* pName, Infos_140B93340* pInfos);   // 0x0000000140BCDCC0
    // iblis: differs this caller tests the result, which the other caller leaves alone
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) bool sub_0000000140BCACF0(const Request_140B93340* pRequest, String_140B93340* pText, Guard_140BC8ED0* pGuard);   // 0x0000000140BCACF0
};
struct Session_140B93340
{
    char unk0x000000[0xF0];
    Store_140B93340 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140B93340
{
    char unk0x0000[0x2AF8];
    Session_140B93340* pSession;            // 0x2AF8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Gets the name of the character that a full BattleTag plays with. Says whether there was one.
// 0x0000000140B93340
bool sub_0000000140B93340(AccountStorage_140B93340* pThis, const Text_140B93340* pBattleTag, String_140B93340* pName)
{
    bool bFound = false;
    if (pThis->IsReady())
    {
        Infos_140B93340 tInfos;
        const int nResult = pThis->pSession->tStore.sub_0000000140BCDCC0(pBattleTag, &tInfos);
        if (tInfos.nCount == 1)
        {
            String_140B93340 tText;
            Guard_140BC8ED0 tGuard(0);
            if (pThis->pSession->tStore.sub_0000000140BCACF0(tInfos.pData, &tText, &tGuard))
            {
                tGuard.Unlock();
                ((String_1400357E0*)pName)->assign(tText.pData, { tText.nSize });
                bFound = pName->nSize > 0;
            }
        }
        else
        {
            if (nResult != 2)
                sub_0000000140B57020("\"AccountStorage\"", 4, "<>", 0, "Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag.");
            else
                sub_0000000140B57020("\"AccountStorage\"", 4, "<>", 0, "Ambiguous BattleTag!?!  This should be impossible.");
        }
    }
    return bFound;
}
