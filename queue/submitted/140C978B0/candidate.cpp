#include <new>
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline unsigned long long Length(const char* szText) { return *szText ? strlen(szText) : 0; }
struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040()
    {
        pData = aBuffer;
        nSize = 0;
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Record_140C98800
{
    char nType;                             // 0x00
    int nMode;                              // 0x04
    short nId;                              // 0x08
    bool b0A;                               // 0x0A
    bool bSelected;                         // 0x0B
    String_000000014005D040 tName;          // 0x10

    Record_140C98800() : nMode(2), b0A(false), bSelected(false) { nType = 2; } 
    Record_140C98800(Record_140C98800&& t) : nType(t.nType), nMode(t.nMode), nId(t.nId), b0A(t.b0A), bSelected(t.bSelected), tName(static_cast<String_000000014005D040&&>(t.tName)) {}
};
struct Array_0000000140C982B0;
struct Array_140C98800;
void sub_0000000140C982B0(Array_0000000140C982B0* pThis);   // 0x0000000140C982B0
void sub_0000000140C98340(Array_140C98800* pThis, unsigned long long nCount);   // 0x0000000140C98340
struct Array_140C98800
{
    Record_140C98800* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bExternal : 1;

    void Clear() { sub_0000000140C982B0(reinterpret_cast<Array_0000000140C982B0*>(this)); }
    void Reserve(unsigned long long n) { sub_0000000140C98340(this, n); }
    void Add(Record_140C98800&& t)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (&pData[nSize]) Record_140C98800(static_cast<Record_140C98800&&>(t));
        ++nSize;
    }
};

struct Page_14029BEF0
{
    unsigned short nId;                     // 0x00
    char unk0x02[6];
};
template <class T>
struct PointerArray
{
    T** data;                               // 0x00
    unsigned long long size;                // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long notOwned : 1;
};
extern PointerArray<Page_14029BEF0> g_0000000141D262B8;   // 0x0000000141D262B8
// iblis: differs its other units each see one array and call it g_array; this one has the name that says which

struct OptionalId_140C978B0
{
    short nValue;                           // 0x00
    bool bHas;                              // 0x02

    unsigned short ValueOr(unsigned short n) const { return bHas ? nValue : n; }
};
struct Filter_140C978B0
{
    char a00[0x18];
    Array_140C98800 tRows;                  // 0x18
    char a30[0x80 - 0x30];
    OptionalId_140C978B0 tPage;             // 0x80

    void sub_0000000140C978B0();
};

// A name without the tag in brackets that a translation may put before it, like "[ms]".
inline const char* SkipTag(const char* szText)
{
    unsigned long long n = strlen(szText);
    while (n && szText[n] != ']')
        --n;
    if (szText[n] == ']' && n >= 3 && szText[n - 3] == '[')
        return szText + n + 1;
    return szText;
}

// Fills the rows with the pages of the item list, and marks the one that is chosen.
// 0x0000000140C978B0
void Filter_140C978B0::sub_0000000140C978B0()
{
    tRows.Clear();
    tRows.Reserve(g_0000000141D262B8.size);
    for (int i = 0; static_cast<unsigned long long>(i) < g_0000000141D262B8.size; ++i)
    {
        Record_140C98800 t;
        const char* const szKey = g_0000000141D262B8.data[i]->unk0x02;
        StringView_0000000140077380 tKey;
        tKey.pData = szKey;
        const unsigned long long nKey = Length(szKey);
        tKey.nSize = nKey;
        const char* const szName = SkipTag(StrGetStringByKey(tKey));
        reinterpret_cast<String_1400357E0*>(&t.tName)->assign(szName, Length(szName));
        t.nId = g_0000000141D262B8.data[i]->nId;
        t.b0A = false;
        t.bSelected = tPage.ValueOr(0xFFFF) == static_cast<short>(g_0000000141D262B8.data[i]->nId);
        tRows.Add(static_cast<Record_140C98800&&>(t));
    }
}
