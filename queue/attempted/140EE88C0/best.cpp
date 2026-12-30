struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }
struct TripleArray_140779200;
bool sub_0000000140779200(TripleArray_140779200* pArray, unsigned int nCount);   // 0x0000000140779200
struct sub_0000000140EB9D00_String;
void sub_0000000140775600(sub_0000000140EB9D00_String* pString, const char* pText, int nLength);   // 0x0000000140775600
// The number that stands for a text.
struct StringId_140EE88C0
{
    int n;
    StringId_140EE88C0() : n(0) {}
    StringId_140EE88C0(const char* p, int nLength) { sub_0000000140775600((sub_0000000140EB9D00_String*)this, p, nLength); }
    
    void Set(const StringId_140EE88C0& t) { n = t.n; }
    void Assign(const char* p, int nLength) { *this = StringId_140EE88C0(p, nLength); }
};
struct Entry_140EE88C0
{
    StringId_140EE88C0 tName;               // 0x00
    int n04;                                // 0x04
    unsigned short n08;                     // 0x08
    Entry_140EE88C0() : n04(0), n08(0) {}
    void Set(const StringId_140EE88C0& t, int a, unsigned short b) { tName = t; n04 = a; n08 = b; }
    void Set2(const struct Text_140EE88C0* p, int a, unsigned short b);
    void Set3(const struct Source_140EE88C0& t);
};
// A text with its length; the top bit of the length says that the characters are elsewhere.
struct Text_140EE88C0
{
    char pad00[0x10];
    int nLength;                            // 0x10
    char pad14[0x0C];
    union { char aText[8]; const char* pText; };   // 0x20
};
static inline unsigned int Length_140EE88C0(const Text_140EE88C0* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
static __forceinline const char* Data_140EE88C0(const Text_140EE88C0* p)
{
    if (!p)
        return nullptr;
    return p->nLength < 0 ? p->pText : p->aText;
}
// A growable array: grown by half plus 8 when full, exactly when empty.
struct Array_140EE88C0
{
    typedef Entry_140EE88C0 T;
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool Set(unsigned int nCount) { return sub_0000000140779200((TripleArray_140779200*)this, nCount); }
    __forceinline bool Room(unsigned int nCount)
    {
        if (nCapacity == 0)
        {
            if (!Set(nCount))
                return false;
        }
        else if (nCount > nCapacity)
        {
            unsigned int nNew;
            if (nCount == 0)
                nNew = 8;
            else
            {
                nNew = nCount + nCount / 2 + 8;
                if (nNew < nCount)
                    return false;
            }
            if (!Set(nNew))
                return false;
        }
        return true;
    }
    __forceinline bool Resize(unsigned int nCount)
    {
        const unsigned int nOld = nSize;
        if (nCount > nOld)
        {
            if (!Room(nCount))
                return false;
            T* const pNew = pData;
            unsigned long long n = nCount;
            for (int i = nOld - nCount; i < 0; ++i)
                new (&pNew[n + i], Place()) T();
        }
        nSize = nCount;
        return true;
    }
};
struct Source_140EE88C0
{
    char pad00[0x50];
    Text_140EE88C0* pName;                  // 0x50
    int n58;                                // 0x58
    unsigned short n5C;                     // 0x5C
};
struct Desc_140EE88C0
{
    char pad00[0x60];
    int n60;                                // 0x60
    int n64;                                // 0x64
    int n68;                                // 0x68
    char pad6C[0x04];
    Source_140EE88C0** apSources;           // 0x70
    unsigned int nSources;                  // 0x78
};
struct Table_140EE88C0
{
    char pad00[0x10];
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    char pad1C[0x04];
    Array_140EE88C0 tEntries;               // 0x20
};
inline void Entry_140EE88C0::Set2(const Text_140EE88C0* p, int a, unsigned short b) { tName = StringId_140EE88C0(Data_140EE88C0(p), Length_140EE88C0(p)); n04 = a; n08 = b; }
inline void Entry_140EE88C0::Set3(const Source_140EE88C0& t) { tName = StringId_140EE88C0(Data_140EE88C0(t.pName), Length_140EE88C0(t.pName)); n04 = t.n58; n08 = t.n5C; }
struct View { Entry_140EE88C0* p; Entry_140EE88C0& operator[](unsigned int i) const { return p[i]; } };
// Fills the table from its description: one entry for each source, named by its text. False when a source is missing.
// 0x0000000140EE88C0
bool sub_0000000140EE88C0(Table_140EE88C0* pTable, const Desc_140EE88C0* pDesc)
{
    pTable->n10 = pDesc->n64;
    pTable->n18 = pDesc->n60;
    pTable->n14 = pDesc->n68;
    if (!pTable->tEntries.Resize(pDesc->nSources))
        return false;
    for (unsigned int i = 0; i < pTable->tEntries.nSize; ++i)
    {
        Entry_140EE88C0* const p = pTable->tEntries.pData;
        const Source_140EE88C0* const pSource = pDesc->apSources[i];
        const unsigned long long k = i * 3ull;
#define e (*(Entry_140EE88C0*)((int*)p + k))

        if (!pSource)
            return false;
        e.tName = StringId_140EE88C0(Data_140EE88C0(pSource->pName), Length_140EE88C0(pSource->pName));
        e.n04 = pSource->n58;
        e.n08 = pSource->n5C;
    }
    return true;
}
