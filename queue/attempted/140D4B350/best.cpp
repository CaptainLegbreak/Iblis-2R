extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140D4B350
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
struct File_140D4B350 : D2LockStrc
{
    RefCount_140D4B350* pRefCount;          // 0x08
    Target_140090FE0* pContents;              // 0x10
    ~File_140D4B350()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct OptionalShared_140095950;
void sub_0000000140095950(OptionalShared_140095950* pOptional);   // 0x0000000140095950
struct OptionalFile_140D4B350
{
    __declspec(align(8)) char aFile[sizeof(File_140D4B350)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_140D4B350& Get() { return *reinterpret_cast<File_140D4B350*>(aFile); }
    ~OptionalFile_140D4B350() { sub_0000000140095950(reinterpret_cast<OptionalShared_140095950*>(this)); }
};
struct Store_140D4B350
{
    File_140D4B350 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
    OptionalFile_140D4B350 sub_00000001407CB6D0(int nFolder, const char* szName);   // 0x00000001407CB6D0
    void sub_00000001407CAA20(bool bWait);   // 0x00000001407CAA20
    bool sub_00000001407CBA60(int nFolder, const char* szName);   // 0x00000001407CBA60
};
void* sub_00000001407CA910();   // 0x00000001407CA910
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140090FE0 does
struct Handle_140090FE0;
void sub_0000000140090FE0(Handle_140090FE0* pHandle);   // 0x0000000140090FE0
struct Owner_1407CA0E0
{
    void DeleteFiles();   // 0x00000001407CA0E0
};
struct Entry_140D4B350
{
    char aUnk00[0x58];                      // 0x00
    int nState;                             // 0x58
};
// The contents of a character's folder: its files.
struct Contents_140D4B350
{
    char aUnk000[0x360];                    // 0x000
    Entry_140D4B350** pFiles;                      // 0x360
    unsigned long long nFiles;              // 0x368
    __forceinline Entry_140D4B350** begin() { return pFiles; }
    __forceinline Entry_140D4B350** end() { return pFiles + nFiles; }
};
static __forceinline bool AllSaved(Contents_140D4B350* pContents)
{
    for (Entry_140D4B350* pFile : *pContents)
        if (pFile->nState != 3)
            return false;
    return true;
}
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
struct String_140D4B350
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_140D4B350(const char* sz) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), sz, *sz ? strlen(sz) : 0); }
    __forceinline ~String_140D4B350()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Slot_1404D4E40;
void sub_00000001404D4E40(Slot_1404D4E40* pLeft, Slot_1404D4E40* pRight);   // 0x00000001404D4E40
struct TaggedSlot14008DC40 { unsigned long long nValue; };
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
extern void* g_000000014179F068[];   // 0x000000014179F068
struct Dialog_140D4B350;
// What the server's answer needs: the dialog and whether it is a first try.
struct Answer_140D4B350
{
    bool* pFlag;                            // 0x00
    Dialog_140D4B350* pDialog;                     // 0x08
};
// A small-buffer callable: bit 0 of its first word marks a heap object.
struct Callback_140D4B350
{
    unsigned long long nValue;              // 0x00
    char aInline[0x20];                     // 0x08
    __forceinline Callback_140D4B350() : nValue(1) {}
    __forceinline Callback_140D4B350(Answer_140D4B350 tAnswer)
    {
        nValue = reinterpret_cast<unsigned long long>(g_000000014179F068);
        *reinterpret_cast<Answer_140D4B350*>(aInline) = tAnswer;
    }
    __forceinline ~Callback_140D4B350() { sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(this)); }
    __forceinline void operator=(Answer_140D4B350 tAnswer)
    {
        Callback_140D4B350 tNew(tAnswer);
        sub_00000001404D4E40(reinterpret_cast<Slot_1404D4E40*>(&tNew), reinterpret_cast<Slot_1404D4E40*>(this));
    }
};
extern const char g_0000000141737690[];   // 0x0000000141737690
// A request to the account service.
struct RequestBase_140D4B350
{
    const void* pVtbl;                      // 0x00
    unsigned int nType;                     // 0x08
    unsigned long long nMask;               // 0x10
    Callback_140D4B350 tCallback;                  // 0x18
    __forceinline RequestBase_140D4B350(unsigned int n) : nType(n), nMask(0x7FFFFFFFFFFFFFFFull) {}
};
struct Request_140D4B350 : RequestBase_140D4B350
{
    unsigned long long nId;                 // 0x40
    String_140D4B350 tName;                        // 0x48
    __forceinline Request_140D4B350(unsigned long long n, const char* szName) : RequestBase_140D4B350(23), nId((pVtbl = g_0000000141737690, n)), tName(szName) {}
    __forceinline ~Request_140D4B350() { pVtbl = g_0000000141737690; }
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Signal_140145E20;
struct Argument_140145E20;
void sub_0000000140C22DD0(Signal_140145E20* pSignal, Argument_140145E20* pArgument);   // 0x0000000140C22DD0
struct Item_140D37580
{
    int nType;                              // 0x00
    unsigned long long nId;                 // 0x08
    char szName[1];                         // 0x10
};
Item_140D37580* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the getter never reads rcx (it writes ecx first), and this caller passes nothing
struct Control;
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
void sub_00000001404C6EE0();   // 0x00000001404C6EE0
void sub_0000000140D4B640();   // 0x0000000140D4B640
extern int g_0000000141DE1624;   // 0x0000000141DE1624
struct TextBox_140D4B350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void SetEnabled(bool bEnabled);   // slot 23
    char aUnk008[0x558 - 0x8];              // 0x008
    const char* szText;                     // 0x558
};
struct Button_140D4B350
{
    char aUnk000[0x57A];                    // 0x000
    bool bDisabled;                         // 0x57A
};
struct Dialog_140D4B350
{
    char aUnk000[0x1A0];                    // 0x000
    TextBox_140D4B350* pTextBox;                   // 0x1A0
    Button_140D4B350* pButton;                     // 0x1A8
    void sub_0000000140D4B350();
};
// Copies a character's files into the folder under the new name.
struct Rename_140D4B350
{
    Dialog_140D4B350* pDialog;                     // 0x00
    Contents_140D4B350* pTo;                       // 0x08
};
void sub_0000000140D4B7F0(Rename_140D4B350 tRename, Target_140090FE0* pFrom);   // 0x0000000140D4B7F0
static __forceinline void Run(File_140D4B350& tFile, const Rename_140D4B350& t)
{
    Rename_140D4B350 tRename(t);
    sub_0000000140090F10(&tFile, tFile);
    sub_0000000140D4B7F0(tRename, tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
}

// Accepts the rename character dialog: a character kept here is saved under the new name and the old one taken away
// once every file is written; for one kept online the server is asked.
// 0x0000000140D4B350
void Dialog_140D4B350::sub_0000000140D4B350()
{
    pTextBox->SetEnabled(false);
    Button_140D4B350* const pAccept = pButton;
    pAccept->bDisabled = true;
    sub_000000014066E050(reinterpret_cast<Control*>(pAccept));
    bool bFlag = false;
    Item_140D37580* pCharacter = sub_00000001404C9460();
    if (pCharacter->nType == 1)
    {
        Store_140D4B350* pStore = static_cast<Store_140D4B350*>(sub_00000001407CA910());
        const int nFolder = g_0000000141DE1624;
        File_140D4B350 tNew = pStore->sub_00000001407CB8B0(nFolder, pTextBox->szText);
        sub_0000000140090F10(&tNew, tNew);
        Contents_140D4B350* pContents = reinterpret_cast<Contents_140D4B350*>(tNew.pContents);
        {
            OptionalFile_140D4B350 tOld = pStore->sub_00000001407CB6D0(nFolder, pCharacter->szName);
            Run(tOld.Get(), Rename_140D4B350{ this, pContents });
            sub_0000000140090FE0(reinterpret_cast<Handle_140090FE0*>(&tNew));
            pStore->sub_00000001407CAA20(true);
            if (AllSaved(pContents))
                pStore->sub_00000001407CBA60(nFolder, pCharacter->szName);
            else
                reinterpret_cast<Owner_1407CA0E0*>(pContents)->DeleteFiles();
        }
        LeaveCriticalSection(tNew.pSection);
        sub_00000001404C6EE0();
        sub_0000000140D4B640();
    }
    else if (pCharacter->nType == 0)
    {
        Request_140D4B350 tRequest(pCharacter->nId, pTextBox->szText);
        tRequest.tCallback = Answer_140D4B350{ &bFlag, this };
        sub_0000000140C22DD0(reinterpret_cast<Signal_140145E20*>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x545490), reinterpret_cast<Argument_140145E20*>(&tRequest));
    }
}
