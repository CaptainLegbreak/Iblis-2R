#include <iso646.h>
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

inline void* AllocBytes(unsigned long long n, unsigned long long nAlign) { return sub_0000000140B3AC60()->Allocate(n, nAlign); }
template<class T> inline T* AllocItems(unsigned long long n) { return static_cast<T*>(sub_0000000140B3AC60()->Allocate(n * sizeof(T), alignof(T))); }

// A 0x38-byte element led by a string whose storage it owns unless the capacity is negative; 0x1401F2C90 moves it.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aRest[0x20];

    String_1400357E0(String_1400357E0&& other);   // 0x00000001401F2C90
    // iblis: differs its move constructor; verified as a function returning the element
    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_1407680E0
{
    String_1400357E0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    String_1400357E0& operator[](unsigned long long i) { return pData[i]; }
    void Reserve(unsigned long long nRequired);
    void Add(const char* pText);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
__forceinline void Vector_1407680E0::Reserve(unsigned long long nWanted)
{
    if (nWanted > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nWanted)
            nNew = nWanted;
        nCapacity = nNew;
        String_1400357E0* const pNew = static_cast<String_1400357E0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(String_1400357E0), 8));
        String_1400357E0* pTo = pNew;
        for (String_1400357E0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pTo, ++p)
            new (pTo) String_1400357E0(static_cast<String_1400357E0&&>(*p));
        for (String_1400357E0 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~String_1400357E0();
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}

String_1400357E0* sub_0000000140142F00(String_1400357E0* pString, const char* pText);   // 0x0000000140142F00
inline void Vector_1407680E0::Add(const char* pText)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    sub_0000000140142F00(&pData[nSize], pText);
    ++nSize;
}
struct Command_1407680E0
{
    char unk0x00[0xE8];
    Vector_1407680E0 tAliases;              // 0xE8
    bool Is(unsigned long long i, const char* sz) const;
};

inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }
inline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }
// Compares two texts without regard to the case of the letters A to Z.
inline int CompareNoCase(const char* sz1, const char* sz2)
{
    int n1, n2;
    do
    {
        n1 = (unsigned char)Lower(*sz1++);
        n2 = (unsigned char)Lower(*sz2++);
    } while (n1 && n1 == n2);
    return n1 - n2;
}

inline bool Command_1407680E0::Is(unsigned long long i, const char* sz) const { return CompareNoCase(sz, tAliases.pData[i].pData) == 0; }
inline bool Has(const Command_1407680E0* pCommand, const char* sz)
{
    bool bFound = false;
    for (unsigned long long i = 0; i < pCommand->tAliases.nSize and !bFound; ++i)
        bFound = CompareNoCase(sz, pCommand->tAliases.pData[i].pData) == 0;
    return bFound;
}
// Gives a command one more name. 8 when it has that name already, else 0.
// 0x00000001407680E0
int sub_00000001407680E0(Command_1407680E0* pCommand, const char* szAlias)
{
    if (Has(pCommand, szAlias))
        return 8;
    pCommand->tAliases.Add(szAlias);
    return 0;
}
