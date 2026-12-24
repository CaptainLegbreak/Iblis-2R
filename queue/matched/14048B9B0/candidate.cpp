extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14048B9B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
struct Target_140080350;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14048B9B0 : D2LockStrc
{
    RefCount_14048B9B0* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_14048B9B0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_14048B9B0
{
    File_14048B9B0 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140080350 does
struct Buffer_14075C6F0
{
    unsigned int Write(const void* pSource, unsigned int nLength);   // 0x000000014075C6F0
};
Buffer_14075C6F0* sub_0000000140758CE0(Target_140080350* pContents, const char* szName, bool bQuiet);   // 0x0000000140758CE0
void sub_0000000140B4CC80(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140B4CC80
#pragma pack(push, 1)
struct Header_14048B9B0
{
    unsigned char aBytes[0xC];              // 0x00
    int nChecksum;                          // 0x0C
    unsigned char aRest[0x193 - 0x10];      // 0x10
};
#pragma pack(pop)
extern Header_14048B9B0 g_0000000141DEF190;   // 0x0000000141DEF190

// The end of a path without its extension: the last dot after the last slash that isn't the name's first character.
static __forceinline const char* FindExtension(const char* szPath)
{
    const char* pDot = nullptr;
    bool bStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*szPath == '.' && !bStart)
            pDot = szPath;
        else
            bStart = false;
    }
    return pDot ? pDot : szPath;
}
static __forceinline int Checksum(const unsigned char* pBytes, int nBytes)
{
    int nSum = 0;
    for (int i = 0; i < nBytes; ++i)
        nSum = pBytes[i] + (nSum < 0) + nSum * 2;
    return nSum;
}

// Writes the character's save header, with its checksum, to the ".d2s" file of the given name.
// 0x000000014048B9B0
bool sub_000000014048B9B0(const char* szName)
{
    Store_14048B9B0* pStore = static_cast<Store_14048B9B0*>(((void*)sub_0000000140759B70()));
    File_14048B9B0 tFile = pStore->sub_000000014075ABC0(0, szName);
    sub_0000000140080280(&tFile, tFile);
    Target_140080350* pContents = tFile.pContents;
    char szPath[0x30C];
    sub_0000000140B4CC80(szPath, sizeof(szPath), szName, FindExtension(szName) - szName, ".d2s");
    Buffer_14075C6F0* pBuffer = sub_0000000140758CE0(pContents, szPath, false);
    g_0000000141DEF190.nChecksum = Checksum(reinterpret_cast<const unsigned char*>(&g_0000000141DEF190), sizeof(Header_14048B9B0));
    const bool bWritten = pBuffer->Write(&g_0000000141DEF190, sizeof(Header_14048B9B0)) != 0;
    LeaveCriticalSection(tFile.pSection);
    return bWritten;
}
