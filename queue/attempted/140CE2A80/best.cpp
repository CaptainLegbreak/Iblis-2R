#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140CE2A80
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
struct Target_140090FE0;
// A named file of the store: its lock, shared with the store, and its contents.
struct File_140CE2A80 : D2LockStrc
{
    RefCount_140CE2A80* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_140CE2A80()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct OptionalShared_140095950;
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950
struct OptionalFile_140CE2A80
{
    __declspec(align(8)) char aFile[sizeof(File_140CE2A80)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_140CE2A80& Get() { return *reinterpret_cast<File_140CE2A80*>(aFile); }
    ~OptionalFile_140CE2A80() { sub_0000000140095950(reinterpret_cast<OptionalShared_140095950*>(this)); }
};
struct Store_140CE2A80
{
    OptionalFile_140CE2A80 sub_00000001407CB6D0(int nFolder, const char* szName);   // 0x00000001407CB6D0
};
void* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140090FE0 does
struct Array_140095B60
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    __forceinline Array_140095B60() : pData(nullptr), nSize(0), nCapacity(0) {}
};
void sub_0000000140095B60(Array_140095B60* pThis, Array_140095B60* pOther);   // 0x0000000140095B60
struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};
struct Object_1400940E0;
void sub_00000001400940E0(Object_1400940E0* pThis);   // 0x00000001400940E0
// A loot filter: its rules and its name.
struct Filter_140CE2A80
{
    Array_140095B60 tRules;                 // 0x00
    String_000000014005D060 tName;          // 0x18
    __forceinline Filter_140CE2A80(Filter_140CE2A80&& tOther) : tName(static_cast<String_000000014005D060&&>((sub_0000000140095B60(&tRules, &tOther.tRules), tOther.tName))) {}
};
struct OptionalFilter_140CE2A80
{
    __declspec(align(16)) char aFilter[0x40];   // 0x00
    bool bHasValue;                         // 0x40
    __forceinline OptionalFilter_140CE2A80() : bHasValue(false) {}
    __forceinline OptionalFilter_140CE2A80(OptionalFilter_140CE2A80&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (tOther.bHasValue)
            new (aFilter) Filter_140CE2A80(static_cast<Filter_140CE2A80&&>(tOther.Get()));
    }
    __forceinline Filter_140CE2A80& Get() { return *reinterpret_cast<Filter_140CE2A80*>(aFilter); }
    __forceinline ~OptionalFilter_140CE2A80()
    {
        if (bHasValue)
            sub_00000001400940E0(reinterpret_cast<Object_1400940E0*>(aFilter));
        bHasValue = false;
    }
};
struct Name_140CE2A80;
struct Reader_140CE2A80
{
    OptionalFilter_140CE2A80* pResult;             // 0x00
    Name_140CE2A80* pName;                         // 0x08
    void sub_0000000140094150(Target_140090FE0* pContents);   // 0x0000000140094150
};
// Runs the reader on the file's contents while it is locked.
static __forceinline void Run(File_140CE2A80& tFile, Reader_140CE2A80 tReader)
{
    sub_0000000140090F10(&tFile, tFile);
    tReader.sub_0000000140094150(tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
}
static __forceinline OptionalFilter_140CE2A80 ReadFilter(Name_140CE2A80* pName)
{
    Store_140CE2A80* pStore = static_cast<Store_140CE2A80*>(sub_00000001407CA910());
    OptionalFile_140CE2A80 tFile = pStore->sub_00000001407CB6D0(0, "Settings");
    if (!tFile.bHasValue)
        return OptionalFilter_140CE2A80();
    OptionalFilter_140CE2A80 tResult;
    Run(tFile.Get(), Reader_140CE2A80{ &tResult, pName });
    return OptionalFilter_140CE2A80(static_cast<OptionalFilter_140CE2A80&&>(tResult));
}
struct Text_140CE2A80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Filters_140CE2A80
{
    char pad000[0x18];
    char tNames[0x20];                      // 0x18
};
struct Source_140CE2A80
{
    void* pList;                            // 0x00
    Filters_140CE2A80* pFilters;                   // 0x08
};
struct Field_140CE2A80
{
    char pad000[0x558];
    Text_140CE2A80 tText;                          // 0x558
};
struct Panel_140CC8F10
{
    void sub_0000000140CC8F10();   // 0x0000000140CC8F10
};
struct Input_140CEC8A0
{
    char pad000[0x1A0];
    Panel_140CC8F10* pPanel;                // 0x1A0
    Source_140CE2A80* pSource;                     // 0x1A8
    char pad1B0[8];
    Field_140CE2A80* pField;                       // 0x1B8
    char pad1C0[8];
    char tName[0x28];                       // 0x1C8
};
bool sub_000000014013F8E0(void* pList, Name_140CE2A80* pName, Text_140CE2A80* pText);   // 0x000000014013F8E0
void sub_0000000140D175F0(Source_140CE2A80* pSource, Text_140CE2A80* pText);   // 0x0000000140D175F0
bool sub_0000000140094350(void* pArg);   // 0x0000000140094350
bool sub_00000001400943C0(void*);   // 0x00000001400943C0
void sub_0000000140093350(void* pName, void* pNames);   // 0x0000000140093350
void sub_0000000140CEC8A0(Input_140CEC8A0* p);   // 0x0000000140CEC8A0

// Renames the chosen loot filter to the text in the field: reads the old one, writes it under the new name, drops the
// old file and refreshes the panel.
// 0x0000000140CE2A80
void sub_0000000140CE2A80(Input_140CEC8A0* pInput)
{
    Field_140CE2A80* pField = pInput->pField;
    if (!pField || !pField->tText.nSize)
        return;
    Source_140CE2A80* pSource = pInput->pSource;
    Name_140CE2A80* const pName = reinterpret_cast<Name_140CE2A80*>(pInput->tName);
    Text_140CE2A80* const pText = &pField->tText;
    if (!sub_000000014013F8E0(pSource->pList, pName, pText))
        return;
    sub_0000000140D175F0(pSource, pText);
    Filters_140CE2A80* const pFilters = pSource->pFilters;
    bool bMoved = false;
    {
        OptionalFilter_140CE2A80 tFilter = ReadFilter(pName);
        if (tFilter.bHasValue)
        {
            if (sub_0000000140094350(pFilters) && sub_00000001400943C0(pName))
            {
                sub_0000000140093350(pName, pFilters->tNames);
                bMoved = true;
            }
        }
    }
    if (!bMoved)
        return;
    if (pInput->pPanel)
    {
        pInput->pPanel->sub_0000000140CC8F10();
        sub_0000000140CEC8A0(pInput);
    }
}
