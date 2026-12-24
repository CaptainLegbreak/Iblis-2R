#include <atomic>
#include <string.h>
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
struct String_140B937A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140B937A0() { nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; aBuffer[0] = 0; }
    ~String_140B937A0()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct UnknownFields_140B937A0
{
    void* pFields;                          // 0x00

    UnknownFields_140B937A0() : pFields(nullptr) {}
    ~UnknownFields_140B937A0();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220
struct Message_00000001410F2100
{
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
};
// A generated protobuf message with three numbers.
struct Id_140B937A0
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140B937A0 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18
    unsigned int nKind;                     // 0x1C
    unsigned int nLimit;                    // 0x20

    __forceinline Id_140B937A0(const Id_140B937A0& from) : pVtbl(g_00000001416DE220), nCachedSize(0), nId(0), nKind(0), nLimit(0)
    {
        memset(&nHasBits, 0, sizeof(nHasBits));
        ((Message_00000001410F2100*)this)->MergeFrom((const Message_00000001410F2100&)from);
    }
    __forceinline ~Id_140B937A0() { pVtbl = g_00000001416DE220; }
};
struct Array_140B8F940;
void sub_0000000140B8F940(Array_140B8F940* pArray);   // 0x0000000140B8F940
// The accounts that a name stands for.
struct Infos_140B937A0
{
    Id_140B937A0* pData;                          // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    Infos_140B937A0() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~Infos_140B937A0() { sub_0000000140B8F940((Array_140B8F940*)this); }
};
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Vector_140B95390
{
    void Reserve(unsigned long long nRequired);   // 0x0000000140B95390
};
struct Text_140B937A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// A list of names.
struct Names_140B937A0
{
    String_140B937A0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Add(const Text_140B937A0& tText)
    {
        if (nSize == nCapacity)
            ((Vector_140B95390*)this)->Reserve(nCapacity + 1);
        sub_000000014005CDB0((String_1400357E0*)&pData[nSize], tText.pData, tText.nSize);
        ++nSize;
    }
};
struct Request_140BCA8B0;
struct Text_140BCA8B0;
struct Store_140B937A0
{
    int sub_0000000140BCDCC0(const Text_140B937A0* pName, Infos_140B937A0* pInfos);   // 0x0000000140BCDCC0
    // iblis: differs this caller tests the result, which the other caller leaves alone
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) bool sub_0000000140BCA8B0(const Request_140BCA8B0* pRequest, Text_140BCA8B0* pName, Guard_140BC8ED0* pGuard);   // 0x0000000140BCA8B0
};
struct Session_140B937A0
{
    char unk0x000000[0xF0];
    Store_140B937A0 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140B937A0
{
    char unk0x0000[0x2AF8];
    Session_140B937A0* pSession;            // 0x2AF8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Lists the names of the characters that a BattleTag stands for, at most twenty. A full tag that nothing is known of
// is listed itself.
// 0x0000000140B937A0
void sub_0000000140B937A0(AccountStorage_140B937A0* pThis, const Text_140B937A0* pBattleTag, Names_140B937A0* pNames)
{
    if (pThis->IsReady())
    {
        Infos_140B937A0 tInfos;
        const int nResult = pThis->pSession->tStore.sub_0000000140BCDCC0(pBattleTag, &tInfos);
        const unsigned long long nCount = tInfos.nCount;
        if (nResult == 2 && nCount == 0)
        {
            pNames->Add(*pBattleTag);
        }
        else
        {
            for (int i = 0; i < nCount && i < 20u; ++i)
            {
                Id_140B937A0 tId(tInfos.pData[i]);
                String_140B937A0 tName;
                Guard_140BC8ED0 tGuard(0);
                if (pThis->pSession->tStore.sub_0000000140BCA8B0((const Request_140BCA8B0*)&tId, (Text_140BCA8B0*)&tName, &tGuard))
                {
                    tGuard.Unlock();
                    pNames->Add((const Text_140B937A0&)tName);
                }
            }
        }
    }
}
