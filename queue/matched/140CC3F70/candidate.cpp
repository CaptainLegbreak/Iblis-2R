extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140CC3F70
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
struct Owner_7CA1F0;
// A named file of the store: its lock, shared with the store, and its contents.
struct Shared_7CA1F0 : D2LockStrc
{
    RefCount_140CC3F70* pRefCount;          // 0x08
    Owner_7CA1F0* pOwner;                   // 0x10
    Shared_7CA1F0(Owner_7CA1F0* p);   // 0x0000000140759450
    ~Shared_7CA1F0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
void sub_0000000140080280(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140080280

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_140CC3F70
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aLocal[0x10];                      // 0x18
    String_140CC3F70(const String_140CC3F70& tOther);
    ~String_140CC3F70()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Owners_140CC3F70
{
    Owner_7CA1F0** pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    __forceinline Owner_7CA1F0** begin() { return pData; }
    __forceinline Owner_7CA1F0** end() { return pData + nSize; }
};
struct Folder_140CC3F70
{
    void* p00;                              // 0x00
    Owners_140CC3F70 tOwners;               // 0x08
    char pad018[0x120 - 0x18];
};
struct Store_140CC3F70
{
    char pad000[0x98];
    Folder_140CC3F70 aFolders[4];           // 0x98
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
struct Finder_140CC3F70
{
    String_140CC3F70* pName;                // 0x00
    bool sub_0000000140CC40E0(Owner_7CA1F0* pOwner);   // 0x0000000140CC40E0
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141E08B14;   // 0x0000000141E08B14

// Looks at each of a folder's files while it is locked, until the visitor says stop.
static __forceinline bool AnyFile(Folder_140CC3F70* const& pFolders, unsigned int nFolder, String_140CC3F70& tName)
{
    struct Range { Owner_7CA1F0** pFirst; Owner_7CA1F0** pLast; };
    Range tRange = { pFolders[nFolder].tOwners.begin(), pFolders[nFolder].tOwners.end() };
    Owner_7CA1F0 **p = tRange.pFirst, **pEnd = tRange.pLast;
    if (p != pEnd)
    {
        Finder_140CC3F70 tVisitor = { &tName };
        for (; p != pEnd; ++p)
        {
        Shared_7CA1F0 tFile(*p);
        const D2FileTimeStrc tTime = {};
        sub_0000000140080280(tTime, tFile);
        const bool bFound = tVisitor.sub_0000000140CC40E0(tFile.pOwner);
        LeaveCriticalSection(tFile.pSection);
        if (bFound)
            return true;
        }
    }
    return false;
}

// Whether one of the player's files has something of that name, looking at each while it is locked. True without
// looking when the state isn't 1.
// 0x0000000140CC3F70
bool sub_0000000140CC3F70(void* pUnused, String_140CC3F70 tName)
{
    if (g_0000000141E08B14 != 1)
        return true;
    Store_140CC3F70* pStore = reinterpret_cast<Store_140CC3F70*>(sub_0000000140759B70());
    return AnyFile(pStore->aFolders, g_PlayerIndex, tName);
}
