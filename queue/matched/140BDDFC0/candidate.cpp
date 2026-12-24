#include <initializer_list>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Blizzard's string: the capacity's top bit is set while the text is in aBuffer.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Path_140BC1320 : String_1400357E0
{
    template <unsigned long long N>
    __forceinline Path_140BC1320(const char (&szText)[N])
    {
        sub_000000014005CDB0(this, szText, *szText ? N - 1 : 0);
    }
    __forceinline ~Path_140BC1320()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

String_1400357E0* sub_00000001401F2BE0(String_1400357E0* pString, const char* pText);   // 0x00000001401F2BE0

typedef void (*CommandHandler_140BC1320)();
void sub_0000000140BDF7F0();   // 0x0000000140BDF7F0
void sub_0000000140BDED90();   // 0x0000000140BDED90
void sub_0000000140BDF0D0();   // 0x0000000140BDF0D0
void sub_0000000140BDF3C0();   // 0x0000000140BDF3C0
void sub_0000000140BDF5E0();   // 0x0000000140BDF5E0

struct Object_1401F0130;
struct CommandEntry_140BC1320;
void sub_000000014005FB00(CommandEntry_140BC1320* pEntry);   // 0x000000014005FB00

// A chat command's name (a string with a 64-byte buffer) and the function that runs it.
struct CommandEntry_140BC1320
{
    char aName[0x58];               // 0x00
    CommandHandler_140BC1320 pfnHandler;   // 0x58

    __forceinline CommandEntry_140BC1320(const char* szName, CommandHandler_140BC1320 pfn)
    {
        sub_00000001401F2BE0((String_1400357E0*)aName, szName);
        pfnHandler = pfn;
    }
    __forceinline ~CommandEntry_140BC1320() { sub_000000014005FB00(this); }
};

struct Node
{
    Node* pNext;                    // 0x00
    void* pText;                    // 0x08
    unsigned long long nLength;     // 0x10
    long long nCapacity;            // 0x18 (negative while the text is inline)
};
typedef CommandEntry_140BC1320 Element;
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

    InsertResult Insert(const Element& tElement);   // 0x00000001401F3180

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
                        sub_0000000140B3AC60()->Free(pText);
                    }
                    sub_0000000140B3AC60()->Free(pNode);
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
    const CommandEntry_140BC1320* first;
    const CommandEntry_140BC1320* last;
};
Table* sub_00000001401F30A0(Table* self, const ElementRange& input);   // 0x00000001401F30A0

struct CommandGroup_140BC1320;
void sub_00000001401F0E80(CommandGroup_140BC1320* pGroup, const String_1400357E0* pPath);   // 0x00000001401F0E80

// Hash table: bucket count, buckets, element count and maximum load factor.
struct HashTable_140BDF980
{
    unsigned long long nBuckets;    // 0x00
    void** ppBuckets;               // 0x08
    unsigned long long nCount;      // 0x10
    float flMaxLoad;                // 0x18

    __forceinline HashTable_140BDF980() 
    {
        nBuckets = 8;
        nCount = 0;
        ppBuckets = nullptr;
        flMaxLoad = 1.0f;
    }
};

// String with a 64-byte buffer of its own.
struct FixedString_140BDF980
{
    char* pData;                    // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x40];             // 0x18

    __forceinline FixedString_140BDF980()
    {
        pData = aBuffer;
        nLength = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000003Full;
    }
};

struct View_140BDF980
{
    const void* pData;              // 0x00
    unsigned long long nCount;      // 0x08

    __forceinline View_140BDF980() { nCount = 0; pData = nullptr; }
};

struct Array_140BDF980
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10

    __forceinline Array_140BDF980() : pData(nullptr), nCount(0), nCapacity(0) {}
};

struct CommandGroup_140BC1320;
void sub_00000001401F0130(Object_1401F0130* pThis);   // 0x00000001401F0130

struct CommandGroup_140BC1320
{
    void* pVtbl;                    // 0x00
    HashTable_140BDF980 tHandlers;  // 0x08
    HashTable_140BDF980 tNames;     // 0x28
    bool bLoaded;                   // 0x48
    FixedString_140BDF980 sName;    // 0x50
    FixedString_140BDF980 sText;    // 0xA8
    Array_140BDF980 t100;           // 0x100
    int n118; int n11C; int n120; int n124;
    Array_140BDF980 t128;           // 0x128

    __forceinline CommandGroup_140BC1320(void* pVtable) : bLoaded(false), n118(0), n11C(0), n120(0), n124(0) { pVtbl = pVtable; }
    __forceinline ~CommandGroup_140BC1320() { sub_00000001401F0130((Object_1401F0130*)this); }

    __forceinline void Register(std::initializer_list<CommandEntry_140BC1320> tEntries)
    {
        sub_00000001401F30A0((Table*)&tHandlers, (const ElementRange&)tEntries);
    }
    void LoadWhisper();
    void LoadMessage();
    void LoadReply();
    void LoadIgnore();
    void LoadUnignore();
};

extern const char g_00000001416A2D30[34];   // 0x00000001416A2D30
extern const char g_00000001416A2CF8[34];   // 0x00000001416A2CF8
extern const char g_00000001416A2CD8[32];   // 0x00000001416A2CD8
extern const char g_00000001416A2CA8[33];   // 0x00000001416A2CA8
extern const char g_00000001416A2DC0[35];   // 0x00000001416A2DC0

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadWhisper()
{
    Register({
        { "SendMessage", &sub_0000000140BDF7F0 },
    });
    {
        Path_140BC1320 tPath(g_00000001416A2D30);   // "data/global/commands/whisper.json"
        sub_00000001401F0E80(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadMessage()
{
    Register({
        { "SendMessage", &sub_0000000140BDF7F0 },
    });
    {
        Path_140BC1320 tPath(g_00000001416A2CF8);   // "data/global/commands/message.json"
        sub_00000001401F0E80(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadReply()
{
    Register({
        { "Reply", &sub_0000000140BDED90 },
    });
    ((Table*)&tNames)->Assign({ { "Reply", &sub_0000000140BDF0D0 } });
    {
        Path_140BC1320 tPath(g_00000001416A2CD8);   // "data/global/commands/reply.json"
        sub_00000001401F0E80(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadIgnore()
{
    Register({
        { "Ignore", &sub_0000000140BDF3C0 },
    });
    {
        Path_140BC1320 tPath(g_00000001416A2CA8);   // "data/global/commands/ignore.json"
        sub_00000001401F0E80(this, &tPath);
    }
}

// Registers the group's commands and reads their description from its JSON file.
__forceinline void CommandGroup_140BC1320::LoadUnignore()
{
    Register({
        { "Unignore", &sub_0000000140BDF5E0 },
    });
    {
        Path_140BC1320 tPath(g_00000001416A2DC0);   // "data/global/commands/unignore.json"
        sub_00000001401F0E80(this, &tPath);
    }
}

extern char g_00000001416A2C38[];   // 0x00000001416A2C38
extern char g_00000001416A2C28[];   // 0x00000001416A2C28
extern char g_00000001416A2C48[];   // 0x00000001416A2C48
extern char g_00000001416A2C58[];   // 0x00000001416A2C58
extern char g_00000001416A2C68[];   // 0x00000001416A2C68

// Registers the whisper, message, reply, ignore and unignore chat commands.
// 0x0000000140BDDFC0
void sub_0000000140BDDFC0()
{
    CommandGroup_140BC1320 tWhisper(g_00000001416A2C38);
    tWhisper.LoadWhisper();
    CommandGroup_140BC1320 tMessage(g_00000001416A2C28);
    tMessage.LoadMessage();
    CommandGroup_140BC1320 tReply(g_00000001416A2C48);
    tReply.LoadReply();
    CommandGroup_140BC1320 tIgnore(g_00000001416A2C58);
    tIgnore.LoadIgnore();
    CommandGroup_140BC1320 tUnignore(g_00000001416A2C68);
    tUnignore.LoadUnignore();
}
