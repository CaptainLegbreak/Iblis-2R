extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct D2CriticalSectionStrc* pSection);

// std::shared_ptr control block.
struct RefCount_140CC75D0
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
struct File_140CC75D0 : D2LockStrc
{
    RefCount_140CC75D0* pRefCount;          // 0x08
    Target_140080350* pContents;              // 0x10
    ~File_140CC75D0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct OptionalShared_140085030;
void sub_0000000140085030(OptionalShared_140085030* pOptional);   // 0x0000000140085030
struct OptionalFile_140CC75D0
{
    __declspec(align(8)) char aFile[sizeof(File_140CC75D0)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline File_140CC75D0& Get() { return *reinterpret_cast<File_140CC75D0*>(aFile); }
    ~OptionalFile_140CC75D0() { sub_0000000140085030(reinterpret_cast<OptionalShared_140085030*>(this)); }
};
struct Store_140CC75D0
{
    File_140CC75D0 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
    OptionalFile_140CC75D0 sub_000000014075A9E0(int nFolder, const char* szName);   // 0x000000014075A9E0
    void sub_0000000140759C80(bool bWait);   // 0x0000000140759C80
    bool sub_000000014075AD70(int nFolder, const char* szName);   // 0x000000014075AD70
};
void* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140080280
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140080350 does
struct Handle_140080350;
void sub_0000000140080350(Handle_140080350* pHandle);   // 0x0000000140080350
struct Owner_140759340
{
    void DeleteFiles();   // 0x0000000140759340
};
struct Entry_140CC75D0
{
    char aUnk00[0x58];                      // 0x00
    int nState;                             // 0x58
};
// The contents of a character's folder: its files.
struct Contents_140CC75D0
{
    char aUnk000[0x360];                    // 0x000
    Entry_140CC75D0** pFiles;                      // 0x360
    unsigned long long nFiles;              // 0x368
    __forceinline Entry_140CC75D0** begin() { return pFiles; }
    __forceinline Entry_140CC75D0** end() { return pFiles + nFiles; }
};
static __forceinline bool AllSaved(Contents_140CC75D0* pContents)
{
    for (Entry_140CC75D0* pFile : *pContents)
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
struct String_140CC75D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    __forceinline String_140CC75D0(const char* sz) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), sz, *sz ? strlen(sz) : 0); }
    __forceinline ~String_140CC75D0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Slot_140488720;
void sub_0000000140488720(Slot_140488720* pLeft, Slot_140488720* pRight);   // 0x0000000140488720
struct TaggedSlot14007E4D0 { unsigned long long nValue; };
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
extern void* g_00000001416B1A28[];   // 0x00000001416B1A28
struct Dialog_140CC75D0;
// What the server's answer needs: the dialog and whether it is a first try.
struct Answer_140CC75D0
{
    bool* pFlag;                            // 0x00
    Dialog_140CC75D0* pDialog;                     // 0x08
};
// A small-buffer callable: bit 0 of its first word marks a heap object.
struct Callback_140CC75D0
{
    unsigned long long nValue;              // 0x00
    char aInline[0x20];                     // 0x08
    __forceinline Callback_140CC75D0() : nValue(1) {}
    __forceinline Callback_140CC75D0(Answer_140CC75D0 tAnswer)
    {
        nValue = reinterpret_cast<unsigned long long>(g_00000001416B1A28);
        *reinterpret_cast<Answer_140CC75D0*>(aInline) = tAnswer;
    }
    __forceinline ~Callback_140CC75D0() { sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(this)); }
    __forceinline void operator=(Answer_140CC75D0 tAnswer)
    {
        Callback_140CC75D0 tNew(tAnswer);
        sub_0000000140488720(reinterpret_cast<Slot_140488720*>(&tNew), reinterpret_cast<Slot_140488720*>(this));
    }
};
extern const char g_000000014164ABA8[];   // 0x000000014164ABA8
// A request to the account service.
struct RequestBase_140CC75D0
{
    const void* pVtbl;                      // 0x00
    unsigned int nType;                     // 0x08
    unsigned long long nMask;               // 0x10
    Callback_140CC75D0 tCallback;                  // 0x18
    __forceinline RequestBase_140CC75D0(unsigned int n) : nType(n), nMask(0x7FFFFFFFFFFFFFFFull) {}
};
struct Request_140CC75D0 : RequestBase_140CC75D0
{
    unsigned long long nId;                 // 0x40
    String_140CC75D0 tName;                        // 0x48
    __forceinline Request_140CC75D0(unsigned long long n, const char* szName) : RequestBase_140CC75D0(23), nId((pVtbl = g_000000014164ABA8, n)), tName(szName) {}
    __forceinline ~Request_140CC75D0() { pVtbl = g_000000014164ABA8; }
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Signal_140120330;
struct Argument_140120330;
void sub_0000000140BA8100(Signal_140120330* pSignal, Argument_140120330* pArgument);   // 0x0000000140BA8100
struct Item_140CB4170
{
    int nType;                              // 0x00
    unsigned long long nId;                 // 0x08
    char szName[1];                         // 0x10
};
Item_140CB4170* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the getter never reads rcx (it writes ecx first), and this caller passes nothing
struct Control;
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710
void sub_000000014047AF60();   // 0x000000014047AF60
void sub_0000000140CC78C0();   // 0x0000000140CC78C0
extern int g_0000000141CF2414;   // 0x0000000141CF2414
struct TextBox_140CC75D0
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
struct Button_140CC75D0
{
    char aUnk000[0x57A];                    // 0x000
    bool bDisabled;                         // 0x57A
};
struct Dialog_140CC75D0
{
    char aUnk000[0x1A0];                    // 0x000
    TextBox_140CC75D0* pTextBox;                   // 0x1A0
    Button_140CC75D0* pButton;                     // 0x1A8
    void sub_0000000140CC75D0();
};
// Copies a character's files into the folder under the new name.
struct Rename_140CC75D0
{
    Dialog_140CC75D0* pDialog;                     // 0x00
    Contents_140CC75D0* pTo;                       // 0x08
};
void sub_0000000140CC7A70(Rename_140CC75D0 tRename, Target_140080350* pFrom);   // 0x0000000140CC7A70
static __forceinline void Run(File_140CC75D0& tFile, const Rename_140CC75D0& t)
{
    Rename_140CC75D0 tRename(t);
    sub_0000000140080280(&tFile, tFile);
    sub_0000000140CC7A70(tRename, tFile.pContents);
    LeaveCriticalSection(tFile.pSection);
}

// Accepts the rename character dialog: a character kept here is saved under the new name and the old one taken away
// once every file is written; for one kept online the server is asked.
// 0x0000000140CC75D0
void Dialog_140CC75D0::sub_0000000140CC75D0()
{
    pTextBox->SetEnabled(false);
    Button_140CC75D0* const pAccept = pButton;
    pAccept->bDisabled = true;
    sub_00000001405FE710(reinterpret_cast<Control*>(pAccept));
    bool bFlag = false;
    Item_140CB4170* pCharacter = sub_000000014047D030();
    if (pCharacter->nType == 1)
    {
        Store_140CC75D0* pStore = static_cast<Store_140CC75D0*>(sub_0000000140759B70());
        const int nFolder = g_0000000141CF2414;
        File_140CC75D0 tNew = pStore->sub_000000014075ABC0(nFolder, pTextBox->szText);
        sub_0000000140080280(&tNew, tNew);
        Contents_140CC75D0* pContents = reinterpret_cast<Contents_140CC75D0*>(tNew.pContents);
        {
            OptionalFile_140CC75D0 tOld = pStore->sub_000000014075A9E0(nFolder, pCharacter->szName);
            Run(tOld.Get(), Rename_140CC75D0{ this, pContents });
            sub_0000000140080350(reinterpret_cast<Handle_140080350*>(&tNew));
            pStore->sub_0000000140759C80(true);
            if (AllSaved(pContents))
                pStore->sub_000000014075AD70(nFolder, pCharacter->szName);
            else
                reinterpret_cast<Owner_140759340*>(pContents)->DeleteFiles();
        }
        LeaveCriticalSection(tNew.pSection);
        sub_000000014047AF60();
        sub_0000000140CC78C0();
    }
    else if (pCharacter->nType == 0)
    {
        Request_140CC75D0 tRequest(pCharacter->nId, pTextBox->szText);
        tRequest.tCallback = Answer_140CC75D0{ &bFlag, this };
        sub_0000000140BA8100(reinterpret_cast<Signal_140120330*>(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x545490), reinterpret_cast<Argument_140120330*>(&tRequest));
    }
}
