extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_14049C400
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
struct File_14049C400 : D2LockStrc
{
    RefCount_14049C400* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_14049C400()
    {
        if (pRefCount)
            pRefCount->Release();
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
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
struct SaveFile_14049C400
{
    void* pLock;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    char aUnk18[0x40];                      // 0x18
    int nState;                             // 0x58
    __forceinline void Cancel()
    {
        AcquireSRWLockExclusive(this);
        nState = 5;
        p10 = nullptr;
        ReleaseSRWLockExclusive(this);
    }
};
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140080350 does
struct Entry_14012F310;
struct Json_14012F310;
Entry_14012F310* sub_0000000140758E30(Json_14012F310* pContents, const char* szName, bool bQuiet);   // 0x0000000140758E30
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
struct String_14005CEA0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct String_1400357E0;
struct String_140B4B100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_140B4B100(const char* pText, unsigned long long nLength);
    __forceinline ~String_140B4B100()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
String_140B4B100 sub_0000000140B4B100(unsigned long long nValue);   // 0x0000000140B4B100
static __forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
// A string with a 32-byte buffer of its own; the top bit of the capacity marks that buffer.
struct Name_14049C400
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x20];                     // 0x18
    __forceinline Name_14049C400(const char* sz)
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        const unsigned long long nLength = Length(sz);
        nCapacity = 0x800000000000001F;
        Assign(sz, nLength);
    }
    __forceinline const char* CStr() const { return pData; }
    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        ((String_1400357E0*)(reinterpret_cast<String_14005CEA0*>(this)))->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline void Append(const char* pText, unsigned long long nLength) { (&((String_1400357E0*)this)->append((const char*)(const_cast<char*>(pText)), nLength)); }
    __forceinline void Append(const String_140B4B100& tText) { Append(tText.pData, tText.nSize); }
    __forceinline ~Name_14049C400()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Remover_14049C400
{
    File_14049C400* pFile;                  // 0x00
    bool sub_000000014049C400(const char* szSuffix, const char* szPrefix, const unsigned long long* pId);
};

// Builds a save file's name from a prefix, an optional number and a suffix, and cancels that file in the locked
// folder; false when there is none.
// 0x000000014049C400
bool Remover_14049C400::sub_000000014049C400(const char* szSuffix, const char* szPrefix, const unsigned long long* pId)
{
    bool bFound = false;
    Name_14049C400 tName(szPrefix);
    if (pId)
    {
        tName.Append(sub_0000000140B4B100(*pId));
    }
    tName.Append(szSuffix, Length(szSuffix));
    File_14049C400& tFile = *pFile;
    sub_0000000140080280(&tFile, tFile);
    SaveFile_14049C400* pSave = reinterpret_cast<SaveFile_14049C400*>(sub_0000000140758E30(reinterpret_cast<Json_14012F310*>(tFile.pContents), tName.CStr(), true));
    if (pSave)
    {
        pSave->Cancel();
        bFound = true;
    }
    LeaveCriticalSection(tFile.pSection);
    return bFound;
}
