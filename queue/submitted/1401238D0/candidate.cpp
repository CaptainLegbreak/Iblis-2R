#include <atomic>
// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct D2CriticalSectionStrc;

// std::shared_ptr control block.
struct RefCount_14012EB10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<long> nUses;                    // 0x08
    std::atomic<long> nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(reinterpret_cast<long volatile*>(&nUses), nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            long nLeft = nWeaks.fetch_sub(1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct Target_140080350;
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Handle_140080350
{
    D2CriticalSectionStrc* pLock;           // 0x00
    RefCount_14012EB10* pRep;                      // 0x08
    Target_140080350* pTarget;              // 0x10
    Handle_140080350(const Handle_140080350& tOther)
    {
        RefCount_14012EB10* const pOther = tOther.pRep;
        pLock = tOther.pLock;
        pRep = pOther;
        if (pRep && !pRep->AddRefIfUsed())
            pLock = nullptr;
        pTarget = tOther.pTarget;
    }
};
void sub_00000001407591F0(Target_140080350* pTarget, Handle_140080350 tHandle);   // 0x00000001407591F0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_14012EB10
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_14012EB10(const String_14012EB10& tOther);
    __forceinline ~String_14012EB10()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Array_1400E8220
{
    char* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390
struct Object_140122F50 { char aUnk[28]; };
extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270
struct Buffer_14075C6F0
{
    void* pLock;                            // 0x00
    Array_1400E8220 tBytes;                 // 0x08
    char pad20[0x38];
    int nState;                             // 0x58

    unsigned int Write(const void* pSource, unsigned int nLength);   // 0x000000014075C6F0
    __forceinline void WriteAt(const void* pSource, unsigned int nLength, unsigned long long nOffset)
    {
        AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
        sub_0000000140121390(&tBytes, tBytes.nCount < nOffset + nLength ? nOffset + nLength : tBytes.nCount);
        memcpy(tBytes.pData + nOffset, pSource, nLength);
        nState = 4;
        ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
    }
    __forceinline void Cancel()
    {
        AcquireSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
        nState = 5;
        tBytes.nCount = 0;
        ReleaseSRWLockExclusive(reinterpret_cast<_RTL_SRWLOCK*>(this));
    }
};
struct Entry_14012F310;
struct Json_14012F310;
Entry_14012F310* sub_0000000140758E30(Json_14012F310* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30
Buffer_14075C6F0* sub_0000000140758CE0(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758CE0
String_14012EB10 sub_000000014047A260();   // 0x000000014047A260
// iblis: differs the string comes back by value, which passes the same hidden pointer as the verified view's argument
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0
extern const int g_0000000141569884;   // 0x0000000141569884

struct Player_1401238D0
{
    const char* szName;                     // 0x00
};
struct SaveKeys_1401238D0
{
    Player_1401238D0* pPlayer;              // 0x00
    bool* pOwnFolder;                       // 0x08
    Handle_140080350* pHandle;              // 0x10

    void sub_00000001401238D0(Target_140080350* pContents);   // 0x00000001401238D0
};

// A key file's name: the player's, the character's number when there is one, and the ending.
static __forceinline void FormatName(char* szPath, unsigned long long nSize, const char* szPlayer, const char* szId, const char* szEnding)
{
    if (szId && szEnding)
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s%s", szPlayer, szId, szEnding);
    else if (szId)
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s", szPlayer, szId);
    else if (szEnding)
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s%s", szPlayer, szEnding);
    else
        sub_00000001400D05A0(szPath, reinterpret_cast<void*>(nSize), "%s", szPlayer);
}

// Writes the key bindings to the player's .ctl file and has the folder written. Off the settings folder the file is
// named after the character, and the older one without its number is dropped.
// 0x00000001401238D0
void SaveKeys_1401238D0::sub_00000001401238D0(Target_140080350* pContents)
{
    char szPath[0x30C];
    FormatName(szPath, sizeof(szPath), pPlayer->szName, !*pOwnFolder ? sub_000000014047A260().pData : nullptr, *pOwnFolder ? ".ctl" : ".ctlo");
    Buffer_14075C6F0* pFile = sub_0000000140758CE0(pContents, szPath, !*pOwnFolder);
    pFile->Write(&g_0000000141569884, 4);
    pFile->WriteAt(g_0000000141D23270, 896, 4);
    sub_00000001407591F0(pContents, Handle_140080350(*pHandle));
    if (!*pOwnFolder)
    {
        FormatName(szPath, sizeof(szPath), pPlayer->szName, nullptr, ".ctlo");
        Buffer_14075C6F0* pOld = reinterpret_cast<Buffer_14075C6F0*>(sub_0000000140758E30(reinterpret_cast<Json_14012F310*>(pContents), szPath, true));
        if (pOld)
            pOld->Cancel();
    }
}
