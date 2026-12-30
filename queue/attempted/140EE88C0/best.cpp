#include <new>
struct TripleArray_140779200;
bool sub_0000000140779200(TripleArray_140779200* pArray, unsigned int nCount);   // 0x0000000140779200
struct sub_0000000140EB9D00_String;
void sub_0000000140775600(sub_0000000140EB9D00_String* pString, const char* pText, int nLength);   // 0x0000000140775600
// The number that stands for a text.
struct StringId_140EE88C0
{
    int n;
    StringId_140EE88C0() : n(0) {}
    StringId_140EE88C0(const struct TextRef_140EE88C0& t);
    StringId_140EE88C0(const char* p, int nLength) { sub_0000000140775600((sub_0000000140EB9D00_String*)this, p, nLength); }
};
struct TextRef_140EE88C0;
struct Entry_140EE88C0
{
    StringId_140EE88C0 tName;               // 0x00
    int n04;                                // 0x04
    unsigned short n08;                     // 0x08
    Entry_140EE88C0() : n04(0), n08(0) {}
};
// A text with its length; long ones are kept apart.
struct Text_140EE88C0
{
    char pad00[0x10];
    unsigned int nLength : 30;              // 0x10
    unsigned int bFlag : 1;
    int bLong : 1;
    char pad14[0x0C];
    union { char sz[8]; const char* p; };   // 0x20
    const char* Get() const
    {
        const char* psz = sz;
        if (bLong)
            psz = *(const char* const*)psz;
        return psz;
    }
    int Length() const { return nLength; }
};
struct TextRef_140EE88C0
{
    const Text_140EE88C0* p;
    const char* Get() const { return p ? p->Get() : nullptr; }
    int Length() const { return p ? p->Length() : 0; }
};
__forceinline StringId_140EE88C0::StringId_140EE88C0(const TextRef_140EE88C0& t) { const int nLength = t.Length(); sub_0000000140775600((sub_0000000140EB9D00_String*)this, t.Get(), nLength); }
__forceinline StringId_140EE88C0 IdOf(const Text_140EE88C0* p)
{
    const char* psz = nullptr;
    int nLength = 0;
    if (p)
    {
        nLength = p->Length();
        psz = p->Get();
    }
    return StringId_140EE88C0(psz, nLength);
}
// A growable array: grown by half plus 8 when full, exactly when empty.
struct Array_140EE88C0
{
    Entry_140EE88C0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    __forceinline Entry_140EE88C0& operator[](unsigned int i) const { return pData[i]; }
    __forceinline Entry_140EE88C0& At(const unsigned int& i) const { Entry_140EE88C0* const p = pData; return p[i]; }
    __forceinline bool SetCapacity(unsigned int nCount) { return sub_0000000140779200((TripleArray_140779200*)this, nCount); }
    __forceinline bool Grow(unsigned int nCount)
    {
        unsigned int nGrow;
        if (!nCount)
            nGrow = nCount + 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
        return SetCapacity(nGrow);
    }
    __forceinline bool Resize(unsigned int nCount)
    {
        const unsigned int nOld = nSize;
        if (nCount > nOld)
        {
            if (nCapacity == 0)
            {
                if (!SetCapacity(nCount))
                    return false;
            }
            else if (nCount > nCapacity)
            {
                if (!Grow(nCount))
                    return false;
            }
            Entry_140EE88C0* const pEnd = pData + nCount;
            for (int i = (int)(nOld - nCount); i < 0; ++i)
            {
                void* const pSlot = &pEnd[i];
                if (pSlot)
                    new (pSlot) Entry_140EE88C0();
            }
        }
        nSize = nCount;
        return true;
    }
};
struct Source_140EE88C0
{
    char pad00[0x50];
    TextRef_140EE88C0 tName;                // 0x50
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
struct View { Entry_140EE88C0* p; Entry_140EE88C0& operator[](unsigned long long i) const { return p[i]; } };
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
        const Source_140EE88C0* const pSource = pDesc->apSources[i];
        Entry_140EE88C0* const pEntries = pTable->tEntries.pData;
        if (!pSource)
            return false;
        pEntries[i].tName = StringId_140EE88C0(pSource->tName.Get(), pSource->tName.Length());
        pEntries[i].n04 = pSource->n58;
        pEntries[i].n08 = pSource->n5C;
    }
    return true;
}
