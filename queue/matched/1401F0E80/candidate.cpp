#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0 { char* pData; unsigned long long nSize, nCapacity; char aBuffer[16]; };
struct View_1400F2880 { const char* pText; unsigned long long nLength; };
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880
union Storage_14050DEF0
{
    unsigned long long nTagged;             // heap pointer | 1, or the object itself
    unsigned char aBuffer[0x48];
};
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther);   // 0x000000014050DEF0
// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    String_140064800(const String_140064800& t)
    {
        sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&t);
    }
    ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_1404D62D0
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_1404D62D0
{
    unsigned long long aWords[10];

    Function_1404D62D0()
    {
        aWords[0] = 1;
    }
    Function_1404D62D0(const Function_1404D62D0& t)
    {
        sub_000000014050DEF0((Storage_14050DEF0*)this, (const Storage_14050DEF0*)&t);
    }
    ~Function_1404D62D0()
    {
        Handler_1404D62D0* p = (*reinterpret_cast<const unsigned char*>(aWords) & 1) ? reinterpret_cast<Handler_1404D62D0*>(aWords[0] & ~1ULL) : reinterpret_cast<Handler_1404D62D0*>(this);
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct Request_1404D62D0
{
    String_140064800 sPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_1404D62D0 tOnLoaded;           // 0xC0

    Request_1404D62D0(const char* t) : sPath(t), nPriority(100) {}
    Request_1404D62D0(const Request_1404D62D0& t) : sPath(t.sPath), nPriority(t.nPriority), tOnLoaded(t.tOnLoaded) {}
};


struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
};
struct JsonValue_1401F0E80
{
    char aUnk0x00[0x0E];                    // 0x00
    unsigned short nFlags;                  // 0x0E

    bool IsObject() const { return nFlags == 3; }
};
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970
    bool sub_0000000140757D50(Request_1404D62D0 tRequest);   // 0x0000000140757D50

    JsonValue_1401F0E80 tValue;              // 0x00
    char aUnk0x10[0x10];                    // 0x10
    Member_0000000140064AF0 tMember;        // 0x20
};
struct Node_1401F1E50
{
    char pad0[0x128];
    Node_1401F1E50* pChildren;              // 0x128
    unsigned long long nChildren;           // 0x130
    char pad138[0x140 - 0x138];
};
struct Command_1401F06D0;
struct Input235760;
struct Outputs235760;
struct Entry_1401F06D0;
struct Array_00000001401F0BC0
{
    Entry_1401F06D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit: pData is storage the array does not own

    Array_00000001401F0BC0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Array_00000001401F0BC0()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
        {
            Entry_1401F06D0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Holder1401F0060
{
    void* pValue;
};
Holder1401F0060* sub_00000001401F0060();   // 0x00000001401F0060
Entry_1401F06D0& sub_00000001401F06D0(const Command_1401F06D0* pCommand, Array_00000001401F0BC0* pEntries);   // 0x00000001401F06D0
void sub_00000001401F0A10(Input235760* input, Outputs235760* output, unsigned long long index);   // 0x00000001401F0A10
void sub_00000001401F0B10(int error, const char* command);   // 0x00000001401F0B10
void sub_00000001401F0BC0(Array_00000001401F0BC0* pThis, unsigned long long nCount);   // 0x00000001401F0BC0
bool sub_00000001401F1060(Node_1401F1E50* pCommand, const JsonValue_1401F0E80* const* ppValue, Node_1401F1E50* pRoot);   // 0x00000001401F1060
int sub_0000000140766820(void* pParser, Entry_1401F06D0* pEntry);   // 0x0000000140766820
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020

inline void AddCommands(Node_1401F1E50* pCommand, Array_00000001401F0BC0* pEntries)
{
    sub_00000001401F06D0(reinterpret_cast<const Command_1401F06D0*>(pCommand), pEntries);
    sub_00000001401F0A10(reinterpret_cast<Input235760*>(pCommand), reinterpret_cast<Outputs235760*>(pEntries), 0);
}
// Counts a node and every node below it.
// 0x00000001401F1E50
__declspec(noinline) static unsigned long long sub_00000001401F1E50(Node_1401F1E50* pNode)
{
    unsigned long long nCount = 1;
    for (int i = 0; i < pNode->nChildren; ++i)
    {
        nCount += sub_00000001401F1E50(&pNode->pChildren[i]);
    }
    return nCount;
}
inline unsigned long long CountCommands(Node_1401F1E50* pNode)
{
    unsigned long long nCount = 1;
    for (int i = 0; i < pNode->nChildren; ++i)
        nCount += sub_00000001401F1E50(&pNode->pChildren[i]);
    return nCount;
}
// Gives a command and those below it to the command window.
inline void RegisterCommand(Holder1401F0060* pHolder, Node_1401F1E50* pCommand)
{
    const unsigned long long nCount = CountCommands(pCommand);
    Array_00000001401F0BC0 tEntries;
    sub_00000001401F0BC0(&tEntries, nCount);
    AddCommands(pCommand, &tEntries);
    const int nError = sub_0000000140766820(pHolder->pValue, tEntries.pData);
    if (nError != 0)
        sub_00000001401F0B10(nError, "RegisterCommand");
}

// Reads a command's definition from its file and registers the command.
// 0x00000001401F0E80
void sub_00000001401F0E80(Node_1401F1E50* pCommand, const String_1400357E0* pPath)
{
    Object_0000000140755B80 tDocument;
    if (tDocument.sub_0000000140757D50(pPath->pData))
    {
        if (tDocument.tValue.IsObject())
        {
            const JsonValue_1401F0E80* pRoot = &tDocument.tValue;
            if (sub_00000001401F1060(pCommand, &pRoot, pCommand))
                RegisterCommand(sub_00000001401F0060(), pCommand);
        }
    }
    else
    {
        sub_0000000140B57020("CommandDefinition", 4, "<>", 0, "Could not load Command file: %s", pPath->pData);
    }
}
