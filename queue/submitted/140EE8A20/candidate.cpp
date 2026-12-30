struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }
struct Array_140775090;
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090
struct sub_0000000140EB9D00_String;
void sub_0000000140775600(sub_0000000140EB9D00_String* pString, const char* pText, int nLength);   // 0x0000000140775600
// The number that stands for a text.
struct StringId_140EE8A20
{
    int n;
    StringId_140EE8A20() : n(0) {}
    StringId_140EE8A20(const char* p, int nLength) { sub_0000000140775600((sub_0000000140EB9D00_String*)this, p, nLength); }
};
struct Entry_140EE8A20
{
    StringId_140EE8A20 tName;               // 0x00
    int n04;                                // 0x04
    Entry_140EE8A20() : n04(0x25) {}
};
// A text with its length; the top bit of the length says that the characters are elsewhere.
struct Text_140EE8A20
{
    char pad00[0x10];
    int nLength;                            // 0x10
    char pad14[0x0C];
    union { char aText[8]; const char* pText; };   // 0x20
};
static inline unsigned int Length_140EE8A20(const Text_140EE8A20* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
static __forceinline const char* Data_140EE8A20(const Text_140EE8A20* p)
{
    if (!p)
        return nullptr;
    return p->nLength < 0 ? p->pText : p->aText;
}
// A growable array: grown by half plus 8 when full, exactly when empty.
struct Array_140EE8A20
{
    typedef Entry_140EE8A20 T;
    T* pData;                               // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool Set(unsigned int nCount) { return sub_0000000140775090((Array_140775090*)this, nCount); }
    __forceinline bool Room(unsigned int nCount)
    {
        unsigned int nNew;
        if (nCapacity == 0)
            nNew = nCount;
        else
        {
            if (nCount <= nCapacity)
                return true;
            nNew = nCount == 0 ? 8 : nCount + 8 + nCount / 2;
            if (nNew < nCount)
                return false;
        }
        return Set(nNew);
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
struct Source_140EE8A20
{
    char pad00[0x50];
    int nKind;                              // 0x50
    int n54;                                // 0x54
    Text_140EE8A20* pName;                  // 0x58
    int n60;                                // 0x60
};
struct Table_140EE8A20
{
    char pad00[0x20];
    Array_140EE8A20 tCustom;                // 0x20
};
struct Out_140EE8A20
{
    int nKind;                              // 0x00
    int n04;                                // 0x04
};
// Copies an entry's kind; for a kind of 100 or more, keeps its name and number in the table of the added kinds.
// 0x0000000140EE8A20
bool sub_0000000140EE8A20(Out_140EE8A20* pOut, const Source_140EE8A20* pSource, Table_140EE8A20* pTable)
{
    pOut->nKind = pSource->nKind;
    pOut->n04 = pSource->n54;
    if (pOut->nKind >= 100)
    {
        const unsigned int nIndex = pOut->nKind - 100;
        if (pTable->tCustom.nSize <= nIndex)
        {
            if (!pTable->tCustom.Resize(nIndex + 1))
                return false;
        }
        pTable->tCustom.pData[nIndex].n04 = pSource->n60;
        pTable->tCustom.pData[nIndex].tName = StringId_140EE8A20(Data_140EE8A20(pSource->pName), Length_140EE8A20(pSource->pName));
    }
    return true;
}
