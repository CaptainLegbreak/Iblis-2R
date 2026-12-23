#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 0x38-byte element led by a string whose storage it owns unless the capacity is negative; 0x140237940 moves it.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aRest[0x20];

    String_140035890(String_140035890&& other);   // 0x0000000140237940
    // iblis: differs its move constructor; verified as a function returning the element
    ~String_140035890()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_1407D9200
{
    String_140035890* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
    void Add(const char* pText);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
inline void Vector_1407D9200::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        String_140035890* pNew = (String_140035890*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(String_140035890), 8);
        String_140035890* pDest = pNew;
        for (String_140035890* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) String_140035890(static_cast<String_140035890&&>(*p));
        for (String_140035890* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~String_140035890();
        if (!bNotOwned)
        {
            String_140035890* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}

String_140035890* sub_00000001401716A0(String_140035890* pString, const char* pText);   // 0x00000001401716A0
inline void Vector_1407D9200::Add(const char* pText)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    sub_00000001401716A0(&pData[nSize], pText);
    ++nSize;
}
struct Command_1407D9200
{
    char unk0x00[0xE8];
    Vector_1407D9200 tAliases;              // 0xE8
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

// Gives a command one more name. 8 when it has that name already, else 0.
// 0x00000001407D9200
int sub_00000001407D9200(Command_1407D9200* pCommand, const char* szAlias)
{
    bool bFound = false;
    unsigned long long i = 0;
    while (i < pCommand->tAliases.nSize && !bFound)
    {
        bFound = CompareNoCase(szAlias, pCommand->tAliases.pData[i].pData) == 0;
        ++i;
    }
    if (bFound)
        return 8;
    pCommand->tAliases.Add(szAlias);
    return 0;
}
