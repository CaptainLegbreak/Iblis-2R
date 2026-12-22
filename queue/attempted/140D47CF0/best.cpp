extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140D47CF0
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
    RefCount_140D47CF0* pRefCount;          // 0x08
    Owner_7CA1F0* pOwner;                   // 0x10
    Shared_7CA1F0(Owner_7CA1F0* p);   // 0x00000001407CA1F0
    ~Shared_7CA1F0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140D47CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aLocal[0x10];                      // 0x18
    String_140D47CF0(const String_140D47CF0& tOther);
    ~String_140D47CF0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Owners_140D47CF0
{
    Owner_7CA1F0** pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    __forceinline Owner_7CA1F0** begin() { return pData; }
    __forceinline Owner_7CA1F0** end() { return pData + nSize; }
};
struct Folder_140D47CF0
{
    void* p00;                              // 0x00
    Owners_140D47CF0 tOwners;               // 0x08
    char pad018[0x120 - 0x18];
};
struct Store_140D47CF0
{
    char pad000[0x98];
    Folder_140D47CF0 aFolders[4];           // 0x98
};
void* sub_00000001407CA910();   // 0x00000001407CA910
struct Finder_140D47CF0
{
    String_140D47CF0* pName;                // 0x00
    bool sub_0000000140D47E60(Owner_7CA1F0* pOwner);   // 0x0000000140D47E60
};
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern int g_0000000141EF7D84;   // 0x0000000141EF7D84

// Looks at each of a folder's files while it is locked, until the visitor says stop.
static __forceinline bool AnyFile(Folder_140D47CF0* pFolders, unsigned int nFolder, String_140D47CF0& tName)
{
    struct Range { Owner_7CA1F0** pFirst; Owner_7CA1F0** pLast; };
    Range tRange = { pFolders[nFolder].tOwners.begin(), pFolders[nFolder].tOwners.end() };
    Owner_7CA1F0 **p = tRange.pFirst, **pEnd = tRange.pLast;
    Finder_140D47CF0 tVisitor = { &tName };
    for (; p != pEnd; ++p)
    {
        Shared_7CA1F0 tFile(*p);
        sub_0000000140090F10(D2FileTimeStrc(), tFile);
        const bool bFound = tVisitor.sub_0000000140D47E60(tFile.pOwner);
        LeaveCriticalSection(tFile.pSection);
        if (bFound)
            return true;
    }
    return false;
}

// Whether one of the player's files has something of that name, looking at each while it is locked. True without
// looking when the state isn't 1.
// 0x0000000140D47CF0
bool sub_0000000140D47CF0(void* pUnused, String_140D47CF0 tName)
{
    if (g_0000000141EF7D84 != 1)
        return true;
    Store_140D47CF0* pStore = static_cast<Store_140D47CF0*>(sub_00000001407CA910());
    return AnyFile(pStore->aFolders, g_PlayerIndex, tName);
}
