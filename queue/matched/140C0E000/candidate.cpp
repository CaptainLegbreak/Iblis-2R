#include <atomic>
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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140C0E000
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140C0E000() : pData(aBuffer), nSize(0), nCapacity(15), bLocal(1) { aBuffer[0] = 0; }
    ~String_140C0E000()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nLength);   // 0x0000000140069E00
struct Request_140C0E000;
struct Text_140C0E000;
struct Array_140C0A610;
void sub_0000000140C0A610(Array_140C0A610* pArray);   // 0x0000000140C0A610
// The accounts that a name stands for.
struct Infos_140C0E000
{
    Request_140C0E000* pData;                          // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Infos_140C0E000() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Infos_140C0E000() { sub_0000000140C0A610((Array_140C0A610*)this); }
};
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct Store_140C0E000
{
    int sub_0000000140C490F0(const Text_140C0E000* pName, Infos_140C0E000* pInfos);   // 0x0000000140C490F0
    // iblis: differs this caller tests the result, which the other caller leaves alone
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) bool sub_0000000140C46120(const Request_140C0E000* pRequest, String_140C0E000* pText, Guard_140C44300* pGuard);   // 0x0000000140C46120
};
struct Session_140C0E000
{
    char unk0x000000[0xF0];
    Store_140C0E000 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140C0E000
{
    char unk0x0000[0x2AF8];
    Session_140C0E000* pSession;            // 0x2AF8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Gets the name of the character that a full BattleTag plays with. Says whether there was one.
// 0x0000000140C0E000
bool sub_0000000140C0E000(AccountStorage_140C0E000* pThis, const Text_140C0E000* pBattleTag, String_140C0E000* pName)
{
    bool bFound = false;
    if (pThis->IsReady())
    {
        Infos_140C0E000 tInfos;
        const int nResult = pThis->pSession->tStore.sub_0000000140C490F0(pBattleTag, &tInfos);
        if (tInfos.nCount == 1)
        {
            String_140C0E000 tText;
            Guard_140C44300 tGuard(0);
            if (pThis->pSession->tStore.sub_0000000140C46120(tInfos.pData, &tText, &tGuard))
            {
                tGuard.Unlock();
                sub_0000000140069E00((String_140035890*)pName, tText.pData, { tText.nSize });
                bFound = pName->nSize > 0;
            }
        }
        else
        {
            if (nResult != 2)
                sub_0000000140BD1C10("\"AccountStorage\"", 4, "<>", 0, "Must pass in a fully resolved BattleTag into GetCharacterNameFromBattleTag.");
            else
                sub_0000000140BD1C10("\"AccountStorage\"", 4, "<>", 0, "Ambiguous BattleTag!?!  This should be impossible.");
        }
    }
    return bFound;
}
