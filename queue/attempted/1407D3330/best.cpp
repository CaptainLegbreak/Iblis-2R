#include <string.h>
#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    ~String_140035890();
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

inline void Free_1407D3330(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

inline String_140035890::~String_140035890()
{
    if (!bNotOwned)
        Free_1407D3330(pData);
}

struct Node_1407D3330
{
    char _unk00[0x30];
    int nValue;                 // 0x30
};

struct Insert_1407D3330
{
    Node_1407D3330* pNode;      // 0x00
    void* _unk08[2];
    bool bInserted;             // 0x18
};

struct Map_1407D3330
{
    Insert_1407D3330 sub_00000001407D34A0(String_140035890* pKey, int* pValue);   // 0x00000001407D34A0
};

extern const unsigned char g_000000014165ACF0[256];   // 0x000000014165ACF0

struct NameTable_1407D3330
{
    char _unk00[0x08];
    void* pLocked;                      // 0x08
    char _unk10[0x08];
    char tMap[0x38 - 0x18];             // 0x18
    int nNext;                          // 0x38
    int nDefault;                       // 0x3C
};

// Adds a name (in lower case) to the table with the next free value and returns its value; an existing name keeps
// its value when bReuse is set. An empty name also becomes the table's default.
// 0x00000001407D3330
int sub_00000001407D3330(NameTable_1407D3330* pThis, const char* szName, bool bReuse)
{
    D2_ASSERT(pThis);
    D2_ASSERT(!pThis->pLocked);

    String_140035890 tName;
    sub_000000014005CDA0(&tName, szName, *szName ? strlen(szName) : 0);
    char* pChar = tName.pData;
    char* pEnd = tName.pData + tName.nSize;
    while (*pChar && pChar < pEnd)
    {
        *pChar = g_000000014165ACF0[(unsigned char)*pChar];
        ++pChar;
    }

    int* pNext = &pThis->nNext;
    if (!tName.nSize)
        pThis->nDefault = *pNext;

    Insert_1407D3330 tResult = reinterpret_cast<Map_1407D3330*>(pThis->tMap)->sub_00000001407D34A0(&tName, pNext);
    if (!tResult.bInserted && bReuse)
        return tResult.pNode->nValue;
    return (*pNext)++;
}
