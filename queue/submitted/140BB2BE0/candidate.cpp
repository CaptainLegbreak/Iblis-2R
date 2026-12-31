#include <string.h>
// The array's iterator: a pointer in a class of its own, as the original's container has it.
template <class T>
struct ArrayIterator
{
    T* p;
    ArrayIterator(T* pItem) : p(pItem) {}
    T& operator*() const { return *p; }
    ArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const ArrayIterator& tOther) const { return p != tOther.p; }
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140C2E2D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_1400844F0;
struct String_1400844F0;
String_1400844F0* sub_00000001400844F0(Map_1400844F0* pMap, const String_140C2E2D0* pKey);   // 0x00000001400844F0

struct LocalString_140BB2BE0 : String_1400357E0
{
    LocalString_140BB2BE0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~LocalString_140BB2BE0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

inline int Compare_140BB2BE0(const String_140C2E2D0& a, const String_140C2E2D0& b)
{
    unsigned long long n = b.nSize < a.nSize ? b.nSize : a.nSize;
    if (n)
    {
        int r = memcmp(a.pData, b.pData, n);
        if (r)
            return r;
    }
    return (int)(a.nSize - b.nSize);
}

template <class T>
struct Array_140BB2BE0
{
    T** pData;                              // 0x00
    int nCount;                             // 0x08
    ArrayIterator<T*> begin() const { return pData; }
    ArrayIterator<T*> end() const { return pData + nCount; }
};

struct Option_140BB2BE0
{
    char pad00[0x38];
    String_140C2E2D0* pName;                // 0x38
    String_140C2E2D0* pValue;               // 0x40
};
struct Section_140BB2BE0
{
    char pad00[0x38];
    String_140C2E2D0* pName;                // 0x38
    Array_140BB2BE0<Option_140BB2BE0> tOptions;   // 0x40
};
struct Document_140BB2BE0
{
    char pad00[0x38];
    Array_140BB2BE0<Section_140BB2BE0> tSections;   // 0x38
};
struct Store_140BB2BE0
{
    char pad00[0x20];
    char tMap[8];                           // 0x20
};
struct Reader_140BB2BE0
{
    char pad00[8];
    Store_140BB2BE0* pStore;                // 0x08
    String_140C2E2D0 tOption;               // 0x10

    void sub_0000000140BB2BE0(const int* pStatus, const Document_140BB2BE0* pDocument);
};

// Copies this reader's option from every section of a parsed document into the store, keyed by section name.
// 0x0000000140BB2BE0
void Reader_140BB2BE0::sub_0000000140BB2BE0(const int* pStatus, const Document_140BB2BE0* pDocument)
{
    if (*pStatus != 0)
        return;
    for (Section_140BB2BE0* pSection : pDocument->tSections)
    {
        LocalString_140BB2BE0 tSection(pSection->pName->pData, pSection->pName->nSize);
        for (Option_140BB2BE0* pOption : pSection->tOptions)
        {
            if (Compare_140BB2BE0(*pOption->pName, tOption) == 0)
            {
                String_140C2E2D0* pValue = pOption->pValue;
                ((String_1400357E0*)sub_00000001400844F0((Map_1400844F0*)pStore->tMap, (const String_140C2E2D0*)&tSection))->assign(pValue->pData, pValue->nSize);
            }
        }
    }
}
