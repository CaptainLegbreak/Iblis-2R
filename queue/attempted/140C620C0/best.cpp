#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140C620C0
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
struct File_140C620C0 : D2LockStrc
{
    RefCount_140C620C0* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_140C620C0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct OptionalShared_140085030;
void sub_0000000140085030(OptionalShared_140085030* pOptional);   // 0x0000000140085030
struct OptionalFile_140C620C0
{
    __declspec(align(8)) char aFile[sizeof(File_140C620C0)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_140C620C0& Get() { return *reinterpret_cast<File_140C620C0*>(aFile); }
    ~OptionalFile_140C620C0() { sub_0000000140085030(reinterpret_cast<OptionalShared_140085030*>(this)); }
};
struct Store_140C620C0
{
    OptionalFile_140C620C0 sub_000000014075A9E0(int nFolder, const char* szName);   // 0x000000014075A9E0
};
void* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140080350 does
struct Array_140085440
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    __forceinline Array_140085440() : pData(nullptr), nSize(0), nCapacity(0) {}
};
void sub_0000000140085440(Array_140085440* pThis, Array_140085440* pOther);   // 0x0000000140085440
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};
struct Object_140083490;
void sub_0000000140083490(Object_140083490* pThis);   // 0x0000000140083490
// A loot filter: its rules and its name.
struct Filter_140C620C0
{
    Array_140085440 tRules;                 // 0x00
    String_000000014005D040 tName;          // 0x18
    __forceinline Filter_140C620C0(Filter_140C620C0&& tOther) : tName(static_cast<String_000000014005D040&&>((sub_0000000140085440(&tRules, &tOther.tRules), tOther.tName))) {}
};
struct OptionalFilter_140C620C0
{
    __declspec(align(16)) char aFilter[0x40];   // 0x00
    bool bHasValue;                         // 0x40
    __forceinline OptionalFilter_140C620C0() : bHasValue(false) {}
    __forceinline OptionalFilter_140C620C0(OptionalFilter_140C620C0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (tOther.bHasValue)
            new (aFilter) Filter_140C620C0(static_cast<Filter_140C620C0&&>(tOther.Get()));
    }
    __forceinline Filter_140C620C0& Get() { return *reinterpret_cast<Filter_140C620C0*>(aFilter); }
    __forceinline ~OptionalFilter_140C620C0()
    {
        if (bHasValue)
            sub_0000000140083490(reinterpret_cast<Object_140083490*>(aFilter));
        bHasValue = false;
    }
};
struct Name_140C620C0;
struct Reader_140C620C0
{
    OptionalFilter_140C620C0* pResult;             // 0x00
    Name_140C620C0* pName;                         // 0x08
    void sub_0000000140083500(Target_140080350* pContents);   // 0x0000000140083500
};
// Runs the reader on the file's contents while it is locked.
static __forceinline void Run(File_140C620C0& tFile, Reader_140C620C0 tReader)
{
    sub_0000000140080280(&tFile, tFile);
    tReader.sub_0000000140083500(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
}
static __forceinline OptionalFilter_140C620C0 ReadFilter(Name_140C620C0* pName)
{
    Store_140C620C0* pStore = static_cast<Store_140C620C0*>(sub_0000000140759B70());
    OptionalFile_140C620C0 tFile = pStore->sub_000000014075A9E0(0, "Settings");
    if (!tFile.bHasValue)
        return OptionalFilter_140C620C0();
    OptionalFilter_140C620C0 tResult;
    Run(tFile.Get(), Reader_140C620C0{ &tResult, pName });
    return OptionalFilter_140C620C0(static_cast<OptionalFilter_140C620C0&&>(tResult));
}
struct Text_140C620C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Filters_140C620C0
{
    char pad000[0x18];
    char tNames[0x20];                      // 0x18
};
struct Source_140C620C0
{
    void* pList;                            // 0x00
    Filters_140C620C0* pFilters;                   // 0x08
};
struct Field_140C620C0
{
    char pad000[0x558];
    Text_140C620C0 tText;                          // 0x558
};
struct Panel_140C4DD00
{
    void sub_0000000140C4DD00();   // 0x0000000140C4DD00
};
struct Input_140C6BD90
{
    char pad000[0x1A0];
    Panel_140C4DD00* pPanel;                // 0x1A0
    Source_140C620C0* pSource;                     // 0x1A8
    char pad1B0[8];
    Field_140C620C0* pField;                       // 0x1B8
    char pad1C0[8];
    char tName[0x28];                       // 0x1C8
};
bool sub_000000014011A4A0(void* pList, Name_140C620C0* pName, Text_140C620C0* pText);   // 0x000000014011A4A0
void sub_0000000140C94BB0(Source_140C620C0* pSource, Text_140C620C0* pText);   // 0x0000000140C94BB0
bool sub_0000000140083750(void* pArg);   // 0x0000000140083750
bool sub_00000001400837C0(void*);   // 0x00000001400837C0
void sub_0000000140082700(void* pName, void* pNames);   // 0x0000000140082700
void sub_0000000140C6BD90(Input_140C6BD90* p);   // 0x0000000140C6BD90

// Renames the chosen loot filter to the text in the field: reads the old one, writes it under the new name, drops the
// old file and refreshes the panel.
// 0x0000000140C620C0
void sub_0000000140C620C0(Input_140C6BD90* pInput)
{
    Field_140C620C0* pField = pInput->pField;
    if (!pField || !pField->tText.nSize)
        return;
    Source_140C620C0* pSource = pInput->pSource;
    Name_140C620C0* const pName = reinterpret_cast<Name_140C620C0*>(pInput->tName);
    Text_140C620C0* const pText = &pField->tText;
    if (!sub_000000014011A4A0(pSource->pList, pName, pText))
        return;
    sub_0000000140C94BB0(pSource, pText);
    Filters_140C620C0* const pFilters = pSource->pFilters;
    bool bMoved = false;
    {
        OptionalFilter_140C620C0 tFilter = ReadFilter(pName);
        if (tFilter.bHasValue)
        {
            if (sub_0000000140083750(pFilters) && sub_00000001400837C0(pName))
            {
                sub_0000000140082700(pName, pFilters->tNames);
                bMoved = true;
            }
        }
    }
    if (!bMoved)
        return;
    if (pInput->pPanel)
    {
        pInput->pPanel->sub_0000000140C4DD00();
        sub_0000000140C6BD90(pInput);
    }
}
