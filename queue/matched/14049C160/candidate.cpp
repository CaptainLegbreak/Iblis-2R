extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a buffer of its own for up to 15 characters; the top bit of its capacity marks storage it does not own.
struct String_140B4B100
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140B4B100(const String_140B4B100& tOther);
    __forceinline ~String_140B4B100()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
String_140B4B100 sub_0000000140B4B100(unsigned long long nValue);   // 0x0000000140B4B100

// std::shared_ptr control block.
struct RefCount_140082070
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
struct D2CriticalSectionStrc;
struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
struct Json_140082070;

// A named file of the store: its lock, shared with the store, and its contents.
struct File_140082070 : D2LockStrc
{
    RefCount_140082070* pRefCount;          // 0x08
    Json_140082070* pContents;              // 0x10

    ~File_140082070()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140082070
{
    File_140082070 sub_000000014075ABC0(int nFolder, const char* szName);   // 0x000000014075ABC0
};
struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Remover_14049C400
{
    File_140082070* pFile;                  // 0x00

    bool sub_000000014049C400(const char* szSuffix, const char* szPrefix, const unsigned long long* pId);   // 0x000000014049C400
};

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140CC7CC0() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            reinterpret_cast<Heap*>((char*)&g_0000000141998D18)->free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0

struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The answer's callback: a function object in place, or a heap pointer when bit 0 is set.
struct Callback_14047ABE0
{
    Tagged14005F1C0 tTarget;                // 0x00
    alignas(8) unsigned char aStorage[0x20];

    Callback_14047ABE0() { tTarget.nValue = 1; }
    ~Callback_14047ABE0()
    {
        sub_0000000140064930_Object* pObject;
        if (tTarget.nValue & 1)
        {
            pObject = reinterpret_cast<sub_0000000140064930_Object*>(tTarget.nValue & ~1ull);
            if (!pObject)
                return;
        }
        else
            pObject = reinterpret_cast<sub_0000000140064930_Object*>(&tTarget);
        pObject->Destroy(0);
        sub_000000014005EF70(&tTarget);
    }
};
void sub_000000014047ABE0(Callback_14047ABE0* pCallback);   // 0x000000014047ABE0

struct ItemRef_14047D860
{
    int nMode;                              // 0x00
    unsigned long long nIndex;              // 0x08
};
void sub_000000014047D860(const ItemRef_14047D860* pRef);   // 0x000000014047D860

struct Optional_14049AC50
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    Optional_14049AC50(int n) { bHasValue = true; nValue = n; }
};
struct State_14049AC50
{
    char aUnk00[0x148];
    int nSlot;                              // 0x148
};
struct Owner_14049AC50
{
    char aUnk00[0x178];
    State_14049AC50* pState;                // 0x178
};
void* sub_000000014049AC50(Owner_14049AC50* pThis, Optional_14049AC50* pMode);   // 0x000000014049AC50

// A saved character of the list.
struct SavedGame_14049C160
{
    void* p00;                              // 0x00
    unsigned long long nId;                 // 0x08
    char szName[0x10];                      // 0x10
};

struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160

struct Entry_14049C8C0
{
    char unk0x00[0x38];
    int nState;                             // 0x38
};
Entry_14049C8C0* sub_000000014049C8C0(void* pEntry);   // 0x000000014049C8C0
// iblis: differs the same object under the type this unit uses
void* sub_0000000140498F70(void* pThis);   // 0x0000000140498F70
// iblis: differs the same object under the type this unit uses
void sub_0000000140498EC0(void* pThis, const void* pValue);   // 0x0000000140498EC0
// iblis: differs the same object under the type this unit uses
void* sub_0000000140499030(void* pThis);   // 0x0000000140499030
// iblis: differs the same object under the type this unit uses
void sub_0000000140C1A400(void* pRequest, void* pCharacter, SavedGame_14049C160* pGame);   // 0x0000000140C1A400

struct Prompt_14049C160
{
    bool bAccepted;                         // 0x00
    Owner_14049AC50* pOwner;                // 0x08
    const char* szError;                    // 0x10
};

inline void RemoveItem(ItemRef_14047D860 tRef)
{
    sub_000000014047D860(&tRef);
}

// Deletes the selected character when the player agreed: tells the server, removes its control and key settings and takes
// it off the list. Otherwise shows the message.
// 0x000000014049C160
void sub_000000014049C160(Prompt_14049C160* pThis)
{
    if (pThis->bAccepted)
    {
        Optional_14049AC50 tMode(0);
        SavedGame_14049C160* pGame = static_cast<SavedGame_14049C160*>(sub_000000014049AC50(pThis->pOwner, &tMode));
        Entry_14049C8C0* pEntry = sub_000000014049C8C0(reinterpret_cast<char*>(sub_0000000140C088E0()) + 0x880);
        void* pCharacter = sub_0000000140498F70(pEntry);
        sub_0000000140498EC0(pCharacter, &static_cast<const String_140B4B100&>(sub_0000000140B4B100(pGame->nId)));
        void* pTarget = sub_0000000140498F70(pEntry);
        void* pRequest = sub_0000000140499030(pEntry);
        sub_0000000140C1A400(pRequest, pTarget, pGame);
        pEntry->nState = 2;
        sub_0000000140C1A160(9);
        Store_140082070* pStore = static_cast<Store_140082070*>(((void*)sub_0000000140759B70()));
        File_140082070 tFile = pStore->sub_000000014075ABC0(g_PlayerIndex, "Settings");
        Remover_14049C400 tRemover = { &tFile };
        if (!tRemover.sub_000000014049C400(".ctlo", pGame->szName, &pGame->nId))
            tRemover.sub_000000014049C400(".ctlo", pGame->szName, nullptr);
        if (!tRemover.sub_000000014049C400(".keyo", pGame->szName, &pGame->nId))
            tRemover.sub_000000014049C400(".keyo", pGame->szName, nullptr);
        ItemRef_14047D860 tRef = { 0, static_cast<unsigned long long>(pThis->pOwner->pState->nSlot) };
        RemoveItem(tRef);
        {
            Callback_14047ABE0 tCallback;
            sub_000000014047ABE0(&tCallback);
        }
    }
    else
    {
        MessageOptions_140CC7CC0 tOptions;
        StringView_1401A9400 tKey("strOk", 5);
        void* pButton = sub_0000000140477D70(&tKey);
        sub_00000001405E6BF0(pThis->szError, pButton, &tOptions);
    }
}
