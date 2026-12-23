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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a buffer of its own for up to 15 characters; the top bit of its capacity marks storage it does not own.
struct String_140BC5440
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140BC5440(const String_140BC5440& tOther);
    __forceinline ~String_140BC5440()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_140BC5440 sub_0000000140BC5440(unsigned long long nValue);   // 0x0000000140BC5440

// std::shared_ptr control block.
struct RefCount_140092CC0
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
struct Json_140092CC0;

// A named file of the store: its lock, shared with the store, and its contents.
struct File_140092CC0 : D2LockStrc
{
    RefCount_140092CC0* pRefCount;          // 0x08
    Json_140092CC0* pContents;              // 0x10

    ~File_140092CC0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct Store_140092CC0
{
    File_140092CC0 sub_00000001407CB8B0(int nFolder, const char* szName);   // 0x00000001407CB8B0
};
struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Remover_1404E8CE0
{
    File_140092CC0* pFile;                  // 0x00

    bool sub_00000001404E8CE0(const char* szSuffix, const char* szPrefix, const unsigned long long* pId);   // 0x00000001404E8CE0
};

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140D4BA40
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            reinterpret_cast<Heap*>((char*)&g_0000000141A87F18)->free(pBuffer);
    }
};
void sub_0000000140656520(const char* pszText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The answer's callback: a function object in place, or a heap pointer when bit 0 is set.
struct Callback_1404C6B60
{
    Tagged14005F1C0 tTarget;                // 0x00
    alignas(8) unsigned char aStorage[0x20];

    Callback_1404C6B60() { tTarget.nValue = 1; }
    ~Callback_1404C6B60()
    {
        sub_0000000140069E80_Object* pObject;
        if (tTarget.nValue & 1)
        {
            pObject = reinterpret_cast<sub_0000000140069E80_Object*>(tTarget.nValue & ~1ull);
            if (!pObject)
                return;
        }
        else
            pObject = reinterpret_cast<sub_0000000140069E80_Object*>(&tTarget);
        pObject->Destroy(0);
        sub_000000014005F1C0(&tTarget);
    }
};
void sub_00000001404C6B60(Callback_1404C6B60* pCallback);   // 0x00000001404C6B60

struct ItemRef_1404C9C90
{
    int nMode;                              // 0x00
    unsigned long long nIndex;              // 0x08
};
void sub_00000001404C9C90(const ItemRef_1404C9C90* pRef);   // 0x00000001404C9C90

struct Optional_1404E74A0
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    Optional_1404E74A0(int n) { bHasValue = true; nValue = n; }
};
struct State_1404E74A0
{
    char aUnk00[0x148];
    int nSlot;                              // 0x148
};
struct Owner_1404E74A0
{
    char aUnk00[0x178];
    State_1404E74A0* pState;                // 0x178
};
void* sub_00000001404E74A0(Owner_1404E74A0* pThis, Optional_1404E74A0* pMode);   // 0x00000001404E74A0

// A saved character of the list.
struct SavedGame_1404E8A40
{
    void* p00;                              // 0x00
    unsigned long long nId;                 // 0x08
    char szName[0x10];                      // 0x10
};

struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
void sub_0000000140C95A90(unsigned long long nIndex);   // 0x0000000140C95A90

struct Entry_1404E91A0
{
    char unk0x00[0x38];
    int nState;                             // 0x38
};
Entry_1404E91A0* sub_00000001404E91A0(void* pEntry);   // 0x00000001404E91A0
// iblis: differs the same object under the type this unit uses
void* sub_00000001404E56B0(void* pThis);   // 0x00000001404E56B0
// iblis: differs the same object under the type this unit uses
void sub_00000001404E5600(void* pThis, const void* pValue);   // 0x00000001404E5600
// iblis: differs the same object under the type this unit uses
void* sub_00000001404E5770(void* pThis);   // 0x00000001404E5770
// iblis: differs the same object under the type this unit uses
void sub_0000000140C95D30(void* pRequest, void* pCharacter, SavedGame_1404E8A40* pGame);   // 0x0000000140C95D30

struct Prompt_1404E8A40
{
    bool bAccepted;                         // 0x00
    Owner_1404E74A0* pOwner;                // 0x08
    const char* szError;                    // 0x10
};

inline void RemoveItem(ItemRef_1404C9C90 tRef)
{
    sub_00000001404C9C90(&tRef);
}

// Deletes the selected character when the player agreed: tells the server, removes its control and key settings and takes
// it off the list. Otherwise shows the message.
// 0x00000001404E8A40
void sub_00000001404E8A40(Prompt_1404E8A40* pThis)
{
    if (pThis->bAccepted)
    {
        Optional_1404E74A0 tMode(0);
        SavedGame_1404E8A40* pGame = static_cast<SavedGame_1404E8A40*>(sub_00000001404E74A0(pThis->pOwner, &tMode));
        Entry_1404E91A0* pEntry = sub_00000001404E91A0(reinterpret_cast<char*>(sub_0000000140C84210()) + 0x880);
        void* pCharacter = sub_00000001404E56B0(pEntry);
        sub_00000001404E5600(pCharacter, &static_cast<const String_140BC5440&>(sub_0000000140BC5440(pGame->nId)));
        void* pTarget = sub_00000001404E56B0(pEntry);
        void* pRequest = sub_00000001404E5770(pEntry);
        sub_0000000140C95D30(pRequest, pTarget, pGame);
        pEntry->nState = 2;
        sub_0000000140C95A90(9);
        Store_140092CC0* pStore = static_cast<Store_140092CC0*>(((void*)sub_00000001407CA910()));
        File_140092CC0 tFile = pStore->sub_00000001407CB8B0(g_PlayerIndex, "Settings");
        Remover_1404E8CE0 tRemover = { &tFile };
        if (!tRemover.sub_00000001404E8CE0(".ctlo", pGame->szName, &pGame->nId))
            tRemover.sub_00000001404E8CE0(".ctlo", pGame->szName, nullptr);
        if (!tRemover.sub_00000001404E8CE0(".keyo", pGame->szName, &pGame->nId))
            tRemover.sub_00000001404E8CE0(".keyo", pGame->szName, nullptr);
        ItemRef_1404C9C90 tRef = { 0, static_cast<unsigned long long>(pThis->pOwner->pState->nSlot) };
        RemoveItem(tRef);
        {
            Callback_1404C6B60 tCallback;
            sub_00000001404C6B60(&tCallback);
        }
    }
    else
    {
        MessageOptions_140D4BA40 tOptions;
        StringView_1401EB9D0 tKey("strOk", 5);
        void* pButton = sub_00000001404C3C50(&tKey);
        sub_0000000140656520(pThis->szError, pButton, &tOptions);
    }
}
