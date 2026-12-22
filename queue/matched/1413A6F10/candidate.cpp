// Stores a value under this entry's name: copies the given text into a string, lower-cases the entry's name in
// place, looks the name up in the owner's string map (inserting it if new) and moves the string into its value.
#include <ctype.h>

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90 : String_140035890
{
    void MoveFrom(String_140035890& tOther);   // 0x0000000140088E90
};
// iblis: differs the verified MoveFrom takes a String_140088E90&; the same layout is viewed through its base here

struct String_140CA9E50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_140095090;
struct String_140095090;
String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey);   // 0x0000000140095090

struct LocalString_1413A6F10 : String_140035890
{
    LocalString_1413A6F10(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~LocalString_1413A6F10()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Owner_1413A6F10
{
    char _unk0x00[0xD0];
    Map_140095090* tValues[1];              // 0xD0: the map itself starts here
};

struct Entry_1413A6F10
{
    char _unk0x00[0x68];
    Owner_1413A6F10* pOwner;                // 0x68
    char _unk0x70[8];
    String_140CA9E50 tName;                 // 0x78
};

struct Setter_1413A6F10
{
    char _unk0x00[0x18];
    Entry_1413A6F10* pEntry;                // 0x18

    int sub_00000001413A6F10(const char* pText, unsigned long long nLength);
};

// 0x00000001413A6F10
int Setter_1413A6F10::sub_00000001413A6F10(const char* pText, unsigned long long nLength)
{
    Entry_1413A6F10* p = pEntry;
    LocalString_1413A6F10 tValue(pText, nLength);
    Map_140095090* pMap = (Map_140095090*)p->pOwner->tValues;
    String_140CA9E50* pName = &p->tName;
    char* pEnd = pName->pData + pName->nSize;
    for (char* pc = pName->pData; pc != pEnd; ++pc)
        *pc = (char)tolower((unsigned char)*pc);
    String_140088E90* pValue = (String_140088E90*)sub_0000000140095090(pMap, pName);
    pValue->MoveFrom(tValue);
    return 0;
}
