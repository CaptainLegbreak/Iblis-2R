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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    ~String_1400357E0();
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline void Free_1407623F0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

inline String_1400357E0::~String_1400357E0()
{
    if (!bNotOwned)
        Free_1407623F0(pData);
}

struct Node_1407623F0
{
    char _unk00[0x30];
    int nValue;                 // 0x30
};

struct Insert_1407623F0
{
    Node_1407623F0* pNode;      // 0x00
    void* _unk08[2];
    bool bInserted;             // 0x18
};

struct Map_1407623F0
{
    Insert_1407623F0 sub_0000000140762560(String_1400357E0* pKey, int* pValue);   // 0x0000000140762560
};

extern const unsigned char g_0000000141578F50[256];   // 0x0000000141578F50

struct NameTable_1407623F0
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
// 0x00000001407623F0
int sub_00000001407623F0(NameTable_1407623F0* pThis, const char* szName, bool bReuse)
{
    D2_ASSERT(pThis);
    D2_ASSERT(!pThis->pLocked);

    String_1400357E0 tName;
    sub_000000014005CDB0(&tName, szName, *szName ? strlen(szName) : 0);
    char* pChar = tName.pData;
    char* pEnd = tName.pData + tName.nSize;
    while (*pChar && pChar < pEnd)
    {
        *pChar = g_0000000141578F50[(unsigned char)*pChar];
        ++pChar;
    }

    int* pNext = &pThis->nNext;
    if (!tName.nSize)
        pThis->nDefault = *pNext;

    Insert_1407623F0 tResult = reinterpret_cast<Map_1407623F0*>(pThis->tMap)->sub_0000000140762560(&tName, pNext);
    if (!tResult.bInserted && bReuse)
        return tResult.pNode->nValue;
    return (*pNext)++;
}
