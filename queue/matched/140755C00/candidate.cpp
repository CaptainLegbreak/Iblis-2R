extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14012F310
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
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
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
struct Json_14012F310
{
    char aUnk000[0x380];
    int nState;                             // 0x380
    char aUnk384[0xC];
    bool bBusy;                             // 0x390
};
// A named file of the store: its lock, shared with the store, and its contents.
struct File_14012F310 : D2LockStrc
{
    RefCount_14012F310* pRefCount;          // 0x08
    Json_14012F310* pContents;              // 0x10
    ~File_14012F310()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Entry_14012F310
{
    char aUnk00[0x8];                       // 0x00
    const char* p08;                        // 0x08
    unsigned long long nSize;               // 0x10
};
struct OptionalShared_140085030;
void sub_0000000140085030(OptionalShared_140085030* pOptional);   // 0x0000000140085030
struct OptionalFile_14012F310
{
    __declspec(align(8)) char aFile[sizeof(File_14012F310)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_14012F310& Get() { return *reinterpret_cast<File_14012F310*>(aFile); }
    ~OptionalFile_14012F310() { sub_0000000140085030(reinterpret_cast<OptionalShared_140085030*>(this)); }
};
struct Store_14012F310
{
    OptionalFile_14012F310 sub_000000014075A9E0(int nFolder, const char* szName);   // 0x000000014075A9E0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140080280
Entry_14012F310* sub_0000000140758E30(Json_14012F310* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30


// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(p + n), nSize(n) {}
    char Peek() const { return pSource == pEnd ? '\0' : *pSource; }
    char Take() { return pSource == pEnd ? '\0' : *pSource++; }
};
struct EncodedInputStream
{
    MemoryStream& tStream;                  // 0x00

    EncodedInputStream(MemoryStream& t) : tStream(t)
    {
        if (static_cast<unsigned char>(tStream.Peek()) == 0xEF)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBB)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBF)
            tStream.Take();
    }
};

struct Object_0000000140755B80
{
    Object_0000000140755B80& ParseStream(EncodedInputStream& tInput);   // 0x0000000140758270
    Object_0000000140755B80& sub_00000001407568C0();   // 0x00000001407568C0
};
Object_0000000140755B80* sub_0000000140755B80();   // 0x0000000140755B80

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(struct _RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(struct _RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int dwMilliseconds);

extern _RTL_SRWLOCK_STUB g_0000000141D3AE20;   // 0x0000000141D3AE20
extern bool g_0000000141E07BCE;   // 0x0000000141E07BCE

struct sub_0000000140746EF0_Client
{
    char unk0x00[0x80];                     // 0x00
    void (*pRelease)(void* pObject);        // 0x80
};
typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
struct Context_1401203D0;
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8

// The client's interface slot when a client is attached (its 0x80 entry hands back the slot for the key), else the
// built-in slot.
inline void** GetInterfaceSlot_140755C00()
{
    if (g_0000000141E51BB0)
    {
        void** (*pfnGetSlot)(void*) = (void** (*)(void*))g_0000000141E51BB0->pRelease;
        return pfnGetSlot(g_000000014189CDE8);
    }
    return ((void**)&g_000000014189CDF8);
}

// Holds a file's lock while it lives.
struct FileLock_140755C00
{
    File_14012F310& tFile;                  // 0x00

    __forceinline FileLock_140755C00(File_14012F310& t) : tFile(t) { sub_0000000140080280(D2FileTimeStrc(), t); }
    __forceinline ~FileLock_140755C00() { LeaveCriticalSection(tFile.pSection); }
};
struct Lock_140755C00
{
    __forceinline Lock_140755C00() { AcquireSRWLockExclusive(&g_0000000141D3AE20); }
    __forceinline ~Lock_140755C00() { ReleaseSRWLockExclusive(&g_0000000141D3AE20); }
};
static __forceinline bool IsBusy(File_14012F310& tFile)
{
    FileLock_140755C00 tLock(tFile);
    return tFile.pContents->nState != 1 && tFile.pContents->bBusy;
}

// Reads the progress of the achievements from the settings folder, once a client is attached; waits until the folder has been read.
// 0x0000000140755C00
void sub_0000000140755C00()
{
    if (*GetInterfaceSlot_140755C00() == nullptr || g_0000000141E07BCE)
        return;
    Store_14012F310* const pStore = reinterpret_cast<Store_14012F310*>(sub_0000000140759B70());
    OptionalFile_14012F310 tFile = pStore->sub_000000014075A9E0(0, "Settings");
    if (!tFile.bHasValue)
    {
        Lock_140755C00 tLock;
        sub_0000000140755B80()->sub_00000001407568C0();
        g_0000000141E07BCE = true;
        return;
    }
    while (IsBusy(tFile.Get()))
        Sleep(1);
    FileLock_140755C00 tFileLock(tFile.Get());
    Entry_14012F310* const pEntry = sub_0000000140758E30(tFile.Get().pContents, "AchievementTracker.json", false);
    Lock_140755C00 tLock;
    sub_0000000140755B80()->sub_00000001407568C0();
    if (pEntry && pEntry->nSize)
    {
        const char* const pData = pEntry->p08;
        const unsigned long long nSize = pEntry->nSize;
        Object_0000000140755B80* const pDocument = sub_0000000140755B80();
        MemoryStream tMemory(pData, nSize);
        EncodedInputStream tInput(tMemory);
        pDocument->ParseStream(tInput);
    }
    g_0000000141E07BCE = true;
}
