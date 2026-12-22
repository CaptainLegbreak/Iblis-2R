extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);
extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_1407CBA60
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
    RefCount_1407CBA60* pRefCount;          // 0x08
    Owner_7CA1F0* pOwner;                   // 0x10
    Shared_7CA1F0(Owner_7CA1F0* p);   // 0x00000001407CA1F0
    ~Shared_7CA1F0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10

struct StringView_1407CBA60
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    __forceinline StringView_1407CBA60(const char* sz) : pText(sz), nLength(*sz ? strlen(sz) : 0) {}
};
struct Name_1407CBA60
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    __forceinline int Compare(const StringView_1407CBA60& tOther) const
    {
        const unsigned long long nShared = tOther.nLength < nLength ? tOther.nLength : nLength;
        const int nOrder = nShared ? memcmp(pText, tOther.pText, nShared) : 0;
        return nOrder ? nOrder : (int)nLength - (int)tOther.nLength;
    }
};
struct Owner_1407CA0E0
{
    void DeleteFiles();   // 0x00000001407CA0E0
};
struct Owner_7CA1F0
{
    Name_1407CBA60 tName;                   // 0x00
};
struct Array_1402CA6E0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};
void sub_00000001402CA6E0(Array_1402CA6E0* pArray, void* const& pValue);   // 0x00000001402CA6E0
struct Owners_1407CBA60
{
    Owner_7CA1F0** pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    __forceinline Owner_7CA1F0** begin() { return pData; }
    __forceinline Owner_7CA1F0** end() { return pData + nSize; }
    __forceinline void Erase(Owner_7CA1F0** pWhere)
    {
        Owner_7CA1F0** const pNext = pWhere + 1;
        memmove(pWhere, pNext, (end() - pNext) * sizeof(*pWhere));
        --nSize;
    }
};
struct Folder_1407CBA60
{
    Owners_1407CBA60 tOwners;               // 0x00
    char pad018[0x120 - 0x18];
};
struct Store_1407CBA60
{
    Array_1402CA6E0 tRemoved;               // 0x00
    char pad018[0xA0 - 0x18];
    Folder_1407CBA60 aFolders[4];           // 0xA0
    __forceinline Owners_1407CBA60& Get(unsigned int n) { return aFolders[n].tOwners; }
    bool sub_00000001407CBA60(unsigned int nFolder, const char* szName);
};

// Takes the file of that name out of the folder, keeps it on the removed list and deletes what it has on disk; false
// when the folder has no such file.
// 0x00000001407CBA60
bool Store_1407CBA60::sub_00000001407CBA60(unsigned int nFolder, const char* szName)
{
    Folder_1407CBA60* const pFolder = &aFolders[nFolder];
    Owners_1407CBA60& tOwners = pFolder->tOwners;
    for (Owner_7CA1F0** p = aFolders[nFolder].tOwners.begin(); p != tOwners.end(); ++p)
    {
        Owner_7CA1F0* pOwner = *p;
        if (!pOwner->tName.Compare(StringView_1407CBA60(szName)))
        {
            pFolder->tOwners.Erase(p);
            sub_00000001402CA6E0(&tRemoved, reinterpret_cast<void* const&>(pOwner));
            Shared_7CA1F0 tFile(pOwner);
            sub_0000000140090F10(D2FileTimeStrc(), tFile);
            reinterpret_cast<Owner_1407CA0E0*>(tFile.pOwner)->DeleteFiles();
            LeaveCriticalSection(tFile.pSection);
            return true;
        }
    }
    return false;
}
