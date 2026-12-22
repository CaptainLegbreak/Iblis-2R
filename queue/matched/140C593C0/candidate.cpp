#include <initializer_list>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Path_140C3C750 : String_140035890
{
    template <unsigned long long N>
    __forceinline Path_140C3C750(const char (&szText)[N])
    {
        sub_000000014005CDA0(this, szText, *szText ? N - 1 : 0);
    }
    __forceinline ~Path_140C3C750()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

String_140035890* sub_0000000140237890(String_140035890* pString, const char* pText);   // 0x0000000140237890

typedef void (*CommandHandler_140C3C750)();
void sub_0000000140C5ABF0();   // 0x0000000140C5ABF0
void sub_0000000140C5A190();   // 0x0000000140C5A190
void sub_0000000140C5A4D0();   // 0x0000000140C5A4D0
void sub_0000000140C5A7C0();   // 0x0000000140C5A7C0
void sub_0000000140C5A9E0();   // 0x0000000140C5A9E0

struct Object_140234E80;
struct CommandEntry_140C3C750;
void sub_00000001401EF550(CommandEntry_140C3C750* pEntry);   // 0x00000001401EF550

// A chat command's name (a string with a 64-byte buffer) and the function that runs it.
struct CommandEntry_140C3C750
{
    char aName[0x58];               // 0x00
    CommandHandler_140C3C750 pfnHandler;   // 0x58

    __forceinline CommandEntry_140C3C750(const char* szName, CommandHandler_140C3C750 pfn)
    {
        sub_0000000140237890((String_140035890*)aName, szName);
        pfnHandler = pfn;
    }
    __forceinline ~CommandEntry_140C3C750() { sub_00000001401EF550(this); }
};

struct Node
{
    Node* pNext;                    // 0x00
    void* pText;                    // 0x08
    unsigned long long nLength;     // 0x10
    long long nCapacity;            // 0x18 (negative while the text is inline)
};
typedef CommandEntry_140C3C750 Element;
struct InsertResult
{
    void* pNode;
    void* pBucket;
    void* pEnd;
    bool bInserted;
};
struct Table
{
    unsigned long long nBuckets;    // 0x00
    Node** ppBuckets;               // 0x08
    unsigned long long nCount;      // 0x10
    float flMaxLoad;                // 0x18

    InsertResult Insert(const Element& tElement);   // 0x0000000140237E30

    __forceinline void Clear()
    {
        if (ppBuckets != nullptr)
        {
            for (unsigned long long nBucket = 0; nBucket < nBuckets; ++nBucket)
            {
                for (Node* pNode = ppBuckets[nBucket]; pNode != nullptr; )
                {
                    Node* pNext = pNode->pNext;
                    if (pNode->nCapacity >= 0)
                    {
                        void* pText = pNode->pText;
                        sub_0000000140BB4BD0()->Free(pText);
                    }
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[nBucket] = nullptr;
            }
        }
        nCount = 0;
    }

    __forceinline void Assign(std::initializer_list<Element> tElements)
    {
        Clear();
        for (const Element& tElement : tElements)
            Insert(tElement);
    }
};
struct ElementRange
{
    const CommandEntry_140C3C750* first;
    const CommandEntry_140C3C750* last;
};
Table* sub_0000000140237D50(Table* self, const ElementRange& input);   // 0x0000000140237D50

struct CommandGroup_140C3C750;
void sub_0000000140235BD0(CommandGroup_140C3C750* pGroup, const String_140035890* pPath);   // 0x0000000140235BD0

// Hash table: bucket count, buckets, element count and maximum load factor.
struct HashTable_140C5AD80
{
    unsigned long long nBuckets;    // 0x00
    void** ppBuckets;               // 0x08
    unsigned long long nCount;      // 0x10
    float flMaxLoad;                // 0x18

    __forceinline HashTable_140C5AD80() 
    {
        nBuckets = 8;
        nCount = 0;
        ppBuckets = nullptr;
        flMaxLoad = 1.0f;
    }
};

// String with a 64-byte buffer of its own.
struct FixedString_140C5AD80
{
    char* pData;                    // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x40];             // 0x18

    __forceinline FixedString_140C5AD80()
    {
        pData = aBuffer;
        nLength = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000003Full;
    }
};

struct View_140C5AD80
{
    const void* pData;              // 0x00
    unsigned long long nCount;      // 0x08

    __forceinline View_140C5AD80() { nCount = 0; pData = nullptr; }
};

struct Array_140C5AD80
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline Array_140C5AD80() : pData(nullptr), nCount(0), nCapacity(0) {}
};

struct CommandGroup_140C3C750;
void sub_0000000140234E80(Object_140234E80* pThis);   // 0x0000000140234E80

struct CommandGroup_140C3C750
{
    void* pVtbl;                    // 0x00
    HashTable_140C5AD80 tHandlers;  // 0x08
    HashTable_140C5AD80 tNames;     // 0x28
    bool bLoaded;                   // 0x48
    FixedString_140C5AD80 sName;    // 0x50
    FixedString_140C5AD80 sText;    // 0xA8
    Array_140C5AD80 t100;           // 0x100
    int n118; int n11C; int n120; int n124;
    Array_140C5AD80 t128;           // 0x128

    __forceinline CommandGroup_140C3C750(void* pVtable) : bLoaded(false), n118(0), n11C(0), n120(0), n124(0) { pVtbl = pVtable; }
    __forceinline ~CommandGroup_140C3C750() { sub_0000000140234E80((Object_140234E80*)this); }

    __forceinline void Register(std::initializer_list<CommandEntry_140C3C750> tEntries)
    {
        sub_0000000140237D50((Table*)&tHandlers, (const ElementRange&)tEntries);
    }
    void LoadWhisper();
    void LoadMessage();
    void LoadReply();
    void LoadIgnore();
    void LoadUnignore();
};

extern const char g_00000001417901C8[34];   // 0x00000001417901C8
extern const char g_0000000141790280[34];   // 0x0000000141790280
extern const char g_00000001417902A8[32];   // 0x00000001417902A8
extern const char g_0000000141790258[33];   // 0x0000000141790258
extern const char g_0000000141790318[35];   // 0x0000000141790318

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadWhisper()
{
    Register({
        { "SendMessage", &sub_0000000140C5ABF0 },
    });
    {
        Path_140C3C750 tPath(g_00000001417901C8);   // "data/global/commands/whisper.json"
        sub_0000000140235BD0(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadMessage()
{
    Register({
        { "SendMessage", &sub_0000000140C5ABF0 },
    });
    {
        Path_140C3C750 tPath(g_0000000141790280);   // "data/global/commands/message.json"
        sub_0000000140235BD0(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadReply()
{
    Register({
        { "Reply", &sub_0000000140C5A190 },
    });
    ((Table*)&tNames)->Assign({ { "Reply", &sub_0000000140C5A4D0 } });
    {
        Path_140C3C750 tPath(g_00000001417902A8);   // "data/global/commands/reply.json"
        sub_0000000140235BD0(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadIgnore()
{
    Register({
        { "Ignore", &sub_0000000140C5A7C0 },
    });
    {
        Path_140C3C750 tPath(g_0000000141790258);   // "data/global/commands/ignore.json"
        sub_0000000140235BD0(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140C3C750::LoadUnignore()
{
    Register({
        { "Unignore", &sub_0000000140C5A9E0 },
    });
    {
        Path_140C3C750 tPath(g_0000000141790318);   // "data/global/commands/unignore.json"
        sub_0000000140235BD0(this, &tPath);
    }
}

extern char g_0000000141790350[];   // 0x0000000141790350
extern char g_0000000141790360[];   // 0x0000000141790360
extern char g_0000000141790340[];   // 0x0000000141790340
extern char g_0000000141790370[];   // 0x0000000141790370
extern char g_0000000141790380[];   // 0x0000000141790380

// Registers the whisper, message, reply, ignore and unignore chat commands.
// 0x0000000140C593C0
void sub_0000000140C593C0()
{
    CommandGroup_140C3C750 tWhisper(g_0000000141790350);
    tWhisper.LoadWhisper();
    CommandGroup_140C3C750 tMessage(g_0000000141790360);
    tMessage.LoadMessage();
    CommandGroup_140C3C750 tReply(g_0000000141790340);
    tReply.LoadReply();
    CommandGroup_140C3C750 tIgnore(g_0000000141790370);
    tIgnore.LoadIgnore();
    CommandGroup_140C3C750 tUnignore(g_0000000141790380);
    tUnignore.LoadUnignore();
}
