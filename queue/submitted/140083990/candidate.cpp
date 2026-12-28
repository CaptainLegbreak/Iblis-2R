// iblis: std:c++17

#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a small buffer of its own; the capacity's top bit marks that buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    String_1400357E0(String_1400357E0&& t);   // 0x000000014005D040
    __forceinline ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void MoveFrom(String_1400357E0& tOther);   // 0x000000014007A040
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }

struct Element_140085EA0
{
    char aData[0x108];
};
void sub_0000000140085EA0(Element_140085EA0* pFirst, Element_140085EA0* pLast);   // 0x0000000140085EA0
struct Entries_140083490
{
    Element_140085EA0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entries_140083490() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __forceinline Entries_140083490(Entries_140083490&& t) : Entries_140083490() { MoveFrom(&t); }
    __forceinline ~Entries_140083490()
    {
        sub_0000000140085EA0(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void MoveFrom(Entries_140083490* pOther);   // 0x0000000140085440
};

// The entries of a filter file and its name.
struct Filter_140086290
{
    Entries_140083490 tEntries;             // 0x00
    String_1400357E0 tName;                 // 0x18
    __forceinline Filter_140086290() {}
};
// The filters as a list holds them.
struct FilterItem
{
    Entries_140083490 tEntries;             // 0x00
    String_1400357E0 tName;                 // 0x18

    __forceinline FilterItem(FilterItem&& t) : tEntries(static_cast<Entries_140083490&&>(t.tEntries)), tName(static_cast<String_1400357E0&&>(t.tName)) {}
    ~FilterItem();   // 0x0000000140083490
};
struct MoveIterator_1400843D0
{
    FilterItem* p;
    MoveIterator_1400843D0(FilterItem* pItem) : p(pItem) {}
    FilterItem&& operator*() const { return (FilterItem&&)*p; }
    MoveIterator_1400843D0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1400843D0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1400843D0& t) const { return p - t.p; }
};
__forceinline void CopyRange(MoveIterator_1400843D0 tBegin, MoveIterator_1400843D0 tEnd, FilterItem* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) FilterItem(*tBegin);
}
// A growable array of filters; the top bit of the capacity word marks storage it does not own.
template <int N> struct Empty { };
struct VectorFields
{
    FilterItem* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline VectorFields() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
};
struct Vector_1400843D0 : VectorFields
{
    template <int N> __forceinline explicit Vector_1400843D0(Empty<N>) {}
    __declspec(noinline) Vector_1400843D0(Vector_1400843D0&& t);
    __forceinline ~Vector_1400843D0()
    {
        for (FilterItem *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            p->~FilterItem();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline void Assign(MoveIterator_1400843D0 tBegin, MoveIterator_1400843D0 tEnd)
    {
        const unsigned long long nCount = tEnd - tBegin;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = static_cast<FilterItem*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(FilterItem), 16));
            bNotOwned = 0;
            nCapacity = nCount;
        }
        CopyRange(tBegin, tEnd, pData);
        nSize = nCount;
    }
    template <bool bEmpty> __forceinline void Take(Vector_1400843D0& t)
    {
        MoveIterator_1400843D0 tFirst(t.pData);
        if (!t.bNotOwned)
        {
            pData = tFirst.p;
            bNotOwned = 0;
            nSize = t.nSize;
            nCapacity = t.nCapacity;
            t.pData = nullptr;
            t.nSize = 0;
            t.nCapacity = 0;
            return;
        }
        if (bEmpty)
            nSize = 0;
        Assign(tFirst, MoveIterator_1400843D0(t.pData + t.nSize));
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            FilterItem* pNew = (FilterItem*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(FilterItem), 0x10);
            FilterItem* pOut = pNew;
            FilterItem* pEnd = pData + nSize;
            for (FilterItem* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) FilterItem(static_cast<FilterItem&&>(*p));
            pEnd = pData + nSize;
            for (FilterItem* p = pData; p != pEnd; ++p)
                p->~FilterItem();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
};

// The verified bodies of 0x00000001400843D0, 0x0000000140084210, 0x0000000140084A20 and 0x00000001400850D0 below, here because the caller was compiled
// knowing them (LTCG): none of them keeps the address of the array.
// 0x00000001400843D0
Vector_1400843D0::Vector_1400843D0(Vector_1400843D0&& t) { Take<false>(t); }
// 0x0000000140084210
static __declspec(noinline) void sub_0000000140084210(Vector_1400843D0* pThis, FilterItem* pFilter)
{
    unsigned long long nIndex = pFilter - pThis->pData;
    if (pThis->nSize == pThis->nCapacity)
        pThis->Reserve(pThis->nCapacity + 1);
    FilterItem* pTo = pThis->pData + pThis->nSize;
    if (nIndex < pThis->nSize)
        new (pTo) FilterItem(static_cast<FilterItem&&>(pThis->pData[nIndex]));
    else
        new (pTo) FilterItem(static_cast<FilterItem&&>(*pFilter));
    ++pThis->nSize;
}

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

// 0x140152D30, inlined by the link: reads a JSON text, with || without a UTF-8 byte order mark, and hands the document on.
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

// The string library's own helpers: a text's length, a search from the end for one of several characters, and a comparison.
static __forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
static __forceinline unsigned long long FindLastOf(const char* pText, unsigned long long nSize, const char* pSet, unsigned long long nPos, unsigned long long nCount)
{
    if (nPos > nSize)
        nPos = nSize;
    if (!nCount)
        return nPos;
    if (!nSize)
        return ~0ull;
    unsigned long long n = nSize - 1;
    if (nPos < n)
        n = nPos;
    for (;;)
    {
        for (unsigned long long i = 0; i < nCount; ++i)
            if (pText[n] == pSet[i])
                return n;
        if (!n)
            break;
        --n;
    }
    return ~0ull;
}
static __forceinline int CompareText(const char* p, const char* q, unsigned long long n) { return n ? memcmp(p, q, n) : 0; }
static __forceinline int Compare(const char* pText, unsigned long long nSize, unsigned long long nPos, unsigned long long nCount, const char* pOther, unsigned long long nOther)
{
    unsigned long long nLeft = nSize - nPos;
    if (nCount < nLeft)
        nLeft = nCount;
    unsigned long long nLeast = nLeft;
    if (nOther < nLeast)
        nLeast = nOther;
    const int nResult = CompareText(pText + nPos, pOther, nLeast);
    if (nResult != 0)
        return nResult;
    return static_cast<int>(nLeft) - static_cast<int>(nOther);
}
// A piece of text.
struct Text
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline unsigned long long size() const { return nSize; }
    __forceinline int compare(unsigned long long nPos, unsigned long long nCount, const char* sz) const
    {
        const unsigned long long n = Length(sz);
        return Compare(pData, nSize, nPos, nCount, sz, n);
    }
};

// A file of the save folder.
struct FileEntry
{
    char aUnk00[0x8];
    Text tData;                             // 0x08
    char aUnk18[0x8];
    Text tName;                             // 0x20

    __forceinline bool HasExtension(const char* sz) const
    {
        const unsigned long long n = strlen(sz);
        return tName.size() >= n && tName.compare(tName.size() - n, n, sz) == 0;
    }
};
struct Files
{
    FileEntry** pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Files() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __forceinline Files(const Files& t);
    __forceinline FileEntry** begin() const { return pData; }
    __forceinline FileEntry** end() const { return pData + nSize; }
    __forceinline ~Files()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline void PushBack(FileEntry* const& pValue);
};
// 0x0000000140084A20
static __declspec(noinline) Files* sub_0000000140084A20(Files* pThis, const Files* pOther)
{
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    pThis->bNotOwned = 0;
    FileEntry** pFirst = pOther->pData;
    FileEntry** const pLast = pFirst + pOther->nSize;
    const unsigned long long nCount = pLast - pFirst;
    pThis->pData = (FileEntry**)sub_0000000140B3AC60()->Allocate(nCount * sizeof(FileEntry*), 16);
    pThis->bNotOwned = 0;
    pThis->nCapacity = nCount;
    for (FileEntry** p = pThis->pData; pFirst != pLast; ++p, ++pFirst)
        *p = *pFirst;
    pThis->nSize = nCount;
    return pThis;
}
// 0x00000001400850D0
static __declspec(noinline) void sub_00000001400850D0(Files* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pThis->nCapacity = nCapacity;
        FileEntry** pNew = (FileEntry**)sub_0000000140B3AC60()->Allocate(nCapacity * 8, 16);
        FileEntry** pDest = pNew;
        for (FileEntry **pSrc = pThis->pData, **pEnd = pThis->pData + pThis->nSize; pSrc != pEnd; ++pSrc, ++pDest)
            *pDest = *pSrc;
        if (!pThis->bNotOwned)
        {
            void* pOld = pThis->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
    }
}
__forceinline Files::Files(const Files& t) { sub_0000000140084A20(this, &t); }
__forceinline void Files::PushBack(FileEntry* const& pValue)
{
    const unsigned long long nIndex = &pValue - pData;
    if (nSize == nCapacity)
        sub_00000001400850D0(this, nCapacity + 1);
    if (nIndex < nSize)
        pData[nSize] = pData[nIndex];
    else
        pData[nSize] = pValue;
    ++nSize;
}

struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* pSection);
// The archive's settings, locked while they are looked at.
struct Archive
{
    char aUnk00[0x360];
    Files tFiles;                           // 0x360
};
struct Lock_140085030
{
    CriticalSection* pSection;              // 0x00
    void* pRefCount;                        // 0x08
    Archive* pArchive;                      // 0x10
};
struct Locked_140085030
{
    alignas(8) char aStorage[0x18];         // 0x00
    bool bHasValue;                         // 0x18

    __forceinline Lock_140085030* operator->() { return reinterpret_cast<Lock_140085030*>(aStorage); }
    ~Locked_140085030();   // 0x0000000140085030
};
struct State_140759B70
{
    Locked_140085030 Lock(unsigned int nFlags, const char* szName);   // 0x000000014075A9E0
};
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140080280(Locked_140085030* pUnused, Locked_140085030& tLock);   // 0x0000000140080280
// iblis: differs nothing passes the unused first argument; this view hands over the lock itself, as 0x140080350 does

struct LootFilterCheckResult
{
    union { String_1400357E0 tText; };      // 0x00
    bool bError;                            // 0x28

    __forceinline ~LootFilterCheckResult() { Reset(); }
    __forceinline void Reset()
    {
        if (bError)
            tText.~String_1400357E0();
        bError = false;
    }
};
LootFilterCheckResult sub_0000000140119FC0(const String_1400357E0& tName);   // 0x0000000140119FC0
// iblis: differs the name is the start of the string object here, whose first two fields are the view

static const char* const g_szFilterExtension = ".fltr";

// Unlocks the settings on the way out.
struct Unlock
{
    Locked_140085030* pLock;
    __forceinline ~Unlock() { LeaveCriticalSection((*pLock)->pSection); }
};
// Collects the filter files.
struct Collect
{
    Files* pFiles;
    __forceinline void operator()(Archive* pArchive) const
    {
        Files tAll(pArchive->tFiles);
        for (FileEntry* pFile : tAll)
            if (pFile->HasExtension(g_szFilterExtension))
                pFiles->PushBack(pFile);
    }
};
template <class T> static __forceinline void With(Locked_140085030& tLock, T t)
{
    Locked_140085030* const pLock = &tLock;
    sub_0000000140080280(pLock, tLock);
    Unlock tUnlock = { &tLock };
    t(tLock->pArchive);
}
static __forceinline bool operator==(const String_1400357E0& a, const String_1400357E0& b) { return Compare(a.pData, a.nSize, 0, a.nSize, b.pData, b.nSize) == 0; }
// Gives the filter a name; false when the name can't be used.
static __forceinline bool SetName(Filter_140086290& tFilter, const String_1400357E0& tName)
{
    bool bSet = false;
    if (!sub_0000000140119FC0(tName).bError)
    {
        tFilter.tName.assign(tName.pData, tName.nSize);
        bSet = true;
    }
    return bSet;
}
static __forceinline String_1400357E0 Substr(const String_1400357E0& t, unsigned long long nPos, unsigned long long nCount)
{
    unsigned long long nLeft = t.nSize - nPos;
    if (nCount < nLeft)
        nLeft = nCount;
    return String_1400357E0(t.pData + nPos, nLeft);
}
static __forceinline String_1400357E0& Ref(String_1400357E0&& t) { return t; }

static __forceinline unsigned long long RFind(const String_1400357E0& t, const char* sz, unsigned long long nPos)
{
    const unsigned long long nCount = Length(sz);
    const unsigned long long nSize = t.nSize;
    const char* const pText = t.pData;
    return FindLastOf(pText, nSize, sz, nPos, nCount);
}
static __forceinline Vector_1400843D0 MoveOut(Vector_1400843D0& t)
{
    Vector_1400843D0 tOut{ Empty<0>() };
    tOut.Take<true>(t);
    return tOut;
}
// Loads up to twenty item filters from the files of the save folder.
// 0x0000000140083990
Vector_1400843D0 sub_0000000140083990()
{
    Vector_1400843D0 tResult{ Empty<0>() };
    Locked_140085030 tLock = sub_0000000140759B70()->Lock(0, "Settings");
    if (!tLock.bHasValue)
        return tResult;
    Files tFiles;
    With(tLock, Collect{ &tFiles });
    for (FileEntry* pFile : tFiles)
    {
        if (pFile->tData.nSize > 0x100000)
            continue;
        if (tResult.nSize >= 20)
            break;
        Filter_140086290 tFilter;
        String_1400357E0 tText(pFile->tData.pData, pFile->tData.nSize);
        if (!ReadFilter(&tText, &tFilter))
            continue;
        String_1400357E0 tName(pFile->tName.pData, pFile->tName.nSize);
        tName.MoveFrom(Ref(Substr(tName, 0, RFind(tName, ".", ~0ull))));
        if (tFilter.tName == tName)
            sub_0000000140084210(&tResult, reinterpret_cast<FilterItem*>(&tFilter));
        else if (SetName(tFilter, tName))
            sub_0000000140084210(&tResult, reinterpret_cast<FilterItem*>(&tFilter));
    }
    return MoveOut(tResult);
}
