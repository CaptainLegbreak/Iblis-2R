#include <string.h>
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140CA9E50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_140095090;
struct String_140095090;
String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey);   // 0x0000000140095090

struct LocalString_140C2DAD0 : String_140035890
{
    LocalString_140C2DAD0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~LocalString_140C2DAD0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

inline int Compare_140C2DAD0(const String_140CA9E50& a, const String_140CA9E50& b)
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
struct Array_140C2DAD0
{
    T** pData;                              // 0x00
    int nCount;                             // 0x08
    T** begin() const { return pData; }
    T** end() const { return pData + nCount; }
};

struct Option_140C2DAD0
{
    char pad00[0x38];
    String_140CA9E50* pName;                // 0x38
    String_140CA9E50* pValue;               // 0x40
};
struct Section_140C2DAD0
{
    char pad00[0x38];
    String_140CA9E50* pName;                // 0x38
    Array_140C2DAD0<Option_140C2DAD0> tOptions;   // 0x40
};
struct Document_140C2DAD0
{
    char pad00[0x38];
    Array_140C2DAD0<Section_140C2DAD0> tSections;   // 0x38
};
struct Store_140C2DAD0
{
    char pad00[0x20];
    char tMap[8];                           // 0x20
};
struct Reader_140C2DAD0
{
    char pad00[8];
    Store_140C2DAD0* pStore;                // 0x08
    String_140CA9E50 tOption;               // 0x10

    void sub_0000000140C2DAD0(const int* pStatus, const Document_140C2DAD0* pDocument);
};

// Copies this reader's option from every section of a parsed document into the store, keyed by section name.
// 0x0000000140C2DAD0
void Reader_140C2DAD0::sub_0000000140C2DAD0(const int* pStatus, const Document_140C2DAD0* pDocument)
{
    if (*pStatus != 0)
        return;
    for (Section_140C2DAD0* pSection : pDocument->tSections)
    {
        LocalString_140C2DAD0 tSection(pSection->pName->pData, pSection->pName->nSize);
        for (Option_140C2DAD0* pOption : pSection->tOptions)
        {
            if (Compare_140C2DAD0(*pOption->pName, tOption) == 0)
            {
                String_140CA9E50* pValue = pOption->pValue;
                sub_0000000140069E00(sub_0000000140095090((Map_140095090*)pStore->tMap, (const String_140CA9E50*)&tSection), pValue->pData, pValue->nSize);
            }
        }
    }
}
