#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                             // 0x00
    unsigned long long nSize;                // 0x08
    unsigned long long capacity;            // 0x10  top bit: pData is the local buffer
    char buffer[16];                        // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = buffer;
        capacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!(capacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }

String_1400357E0* sub_0000000140084AD0(String_1400357E0* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
// iblis: differs the text and the result are strings here

struct Element_140085EA0
{
    char aData[0x108];
};
void sub_0000000140085EA0(Element_140085EA0* pFirst, Element_140085EA0* pLast);   // 0x0000000140085EA0

struct Entries_140083490
{
    Element_140085EA0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: not owned

    __forceinline Entries_140083490() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline void Clear()
    {
        sub_0000000140085EA0(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

// The entries of a filter file and its name.
struct Filter_140086290
{
    Entries_140083490 tEntries;             // 0x00
    String_1400357E0 tName;                 // 0x18

    __forceinline Filter_140086290() {}
};
Filter_140086290* sub_0000000140086290(Filter_140086290* self, const Filter_140086290* source);   // 0x0000000140086290
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140083490(Filter_140086290* pThis);   // 0x0000000140083490
// iblis: differs the same object, seen through the types this unit names

// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(p + n), nSize(n) {}
    char Peek() const { return pSource == pEnd ? '\0' : *pSource; }
    char Take() { return pSource == pEnd ? '\0' : *pSource++; }
};

struct EncodedInputStream
{
    MemoryStream& tStream;                  // 0x00

    EncodedInputStream(MemoryStream& t) : tStream(t)
    {
        if (static_cast<unsigned char>(tStream.Peek()) == 0xEF)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBB)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBF)
            tStream.Take();
    }
};

struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0

    char aData[0x30];
};

struct Document_140758270
{
    char aUnk00[0x10];                      // 0x00
    char aUnk10[0x10];                      // 0x10
    Member_0000000140064AF0 tStack;         // 0x20
    int nParseError;                        // 0x50
    unsigned long long nErrorOffset;        // 0x58

    Document_140758270();   // 0x0000000140063E90
    ~Document_140758270() { Clear(); }
    void Clear();   // 0x0000000140064970
    Document_140758270& ParseStream(EncodedInputStream& tInput);   // 0x0000000140758270
    bool HasParseError() const { return nParseError != 0; }
};

bool sub_0000000140152E30(Document_140758270* pDocument, Filter_140086290* pResult);   // 0x0000000140152E30
// iblis: differs the result is a filter here

// 0x140152D30, inlined by the link: reads a JSON text, with or without a UTF-8 byte order mark, and hands the document on.
__forceinline bool ReadFilter(const String_1400357E0* pText, Filter_140086290* pResult)
{
    bool bRead = false;
    Document_140758270 tDocument;
    const char* const pData = pText->pData;
    const unsigned long long nSize = pText->nSize;
    MemoryStream tMemory(pData, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    if (!tDocument.HasParseError())
        bRead = sub_0000000140152E30(&tDocument, pResult);
    return bRead;
}

struct Optional
{
    union { Filter_140086290 tValue; };     // 0x00
    bool bHasValue;                         // 0x40

    __forceinline Optional(const Filter_140086290& t) : bHasValue(true) { sub_0000000140086290(&tValue, &t); }
    __forceinline ~Optional()
    {
        if (bHasValue)
            sub_0000000140083490(&tValue);
    }
};

struct Target_140085F50;
void sub_0000000140085F50(Optional* pFilter, Target_140085F50* pTarget);   // 0x0000000140085F50

struct Owner_140758E30;
struct Entry_140758E30
{
    char aUnk00[0x8];
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};
Entry_140758E30* sub_0000000140758E30(Owner_140758E30* pOwner, const char* pName, bool bIgnoreCase);   // 0x0000000140758E30
// iblis: differs the same object, seen through the types this unit names

struct Reader_140083500
{
    Target_140085F50* pTarget;              // 0x00
    const char** ppName;                    // 0x08
};

// The function's own filter: the name goes first, then the entries through their clearing member, which leaves a null pointer.
struct LocalFilter
{
    union { Filter_140086290 tFilter; };    // 0x00

    __forceinline LocalFilter() : tFilter() {}
    __forceinline ~LocalFilter()
    {
        tFilter.tName.~String_1400357E0();
        tFilter.tEntries.Clear();
    }
};

// Finds the named filter file in an archive, reads it and hands it to the target.
// 0x0000000140083500
void sub_0000000140083500(Reader_140083500* pThis, Owner_140758E30* pArchive)
{
    String_1400357E0 tPath;
    sub_0000000140084AD0(&tPath, "%s%s", *pThis->ppName, ".fltr");
    Entry_140758E30* pEntry = sub_0000000140758E30(pArchive, tPath.pData, true);
    if (!pEntry)
        return;
    LocalFilter tLocal;
    Filter_140086290& tFilter = tLocal.tFilter;
    String_1400357E0 tText(pEntry->pData, pEntry->nSize);
    if (ReadFilter(&tText, &tFilter))
    {
        Target_140085F50* pTarget = pThis->pTarget;
        Optional tResult(tFilter);
        sub_0000000140085F50(&tResult, pTarget);
    }
}
