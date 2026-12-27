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

struct Owner_14049B870;
void sub_000000014049B870(Owner_14049B870*);   // 0x000000014049B870
struct Entry_14049C970
{
    char unk0x00[0x30];
    int nState;                             // 0x30
};
struct Owner_14049C970;
// iblis: differs the same object under the type this unit uses
Entry_14049C970* sub_000000014049C970(Owner_14049C970* pOwner);   // 0x000000014049C970
// iblis: differs the same object under the type this unit uses
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client {
class CharacterDetails;
class GameContext;
struct CharacterConverted
{
    CharacterDetails* mutable_character_details();   // 0x0000000140498F70
};
struct ChangedInputMethod
{
    GameContext* mutable_game_context();   // 0x0000000140499030
};
} } } }
void sub_0000000140C1A400(void* pRequest, void* pCharacter, SavedGame_14049C160* pGame);   // 0x0000000140C1A400

struct Prompt_14049D000
{
    void* p00;                              // 0x00
    bool bAccepted;                         // 0x08
    Owner_14049AC50* pOwner;                // 0x10
    const char* szError;                    // 0x18
};
inline void Close_14049D000()
{
    Callback_14047ABE0 tCallback;
    sub_000000014047ABE0(&tCallback);
}

// Sends the selected character when the player agreed. Otherwise shows the message.
// 0x000000014049D000
void sub_000000014049D000(Prompt_14049D000* pThis)
{
    if (pThis->bAccepted)
    {
        Close_14049D000();
        sub_000000014049B870(reinterpret_cast<Owner_14049B870*>(pThis->pOwner));
        Optional_14049AC50 tMode(1);
        SavedGame_14049C160* pGame = static_cast<SavedGame_14049C160*>(sub_000000014049AC50(pThis->pOwner, &tMode));
        Entry_14049C970* pEntry = sub_000000014049C970(reinterpret_cast<Owner_14049C970*>(reinterpret_cast<char*>(sub_0000000140C088E0()) + 0x750));
        void* pCharacter = reinterpret_cast<Blizzard::Telemetry::Fenway::Client::CharacterConverted*>(pEntry)->mutable_character_details();
        void* pRequest = reinterpret_cast<Blizzard::Telemetry::Fenway::Client::ChangedInputMethod*>(pEntry)->mutable_game_context();
        sub_0000000140C1A400(pRequest, pCharacter, pGame);
        pEntry->nState = 2;
        sub_0000000140C1A160(7);
    }
    else
    {
        MessageOptions_140CC7CC0 tOptions;
        StringView_1401A9400 tKey("strOk", 5);
        void* pButton = sub_0000000140477D70(&tKey);
        sub_00000001405E6BF0(pThis->szError, pButton, &tOptions);
    }
}
