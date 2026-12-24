// Stores a value under this entry's name: copies the given text into a string, lower-cases the entry's name in
// place, looks the name up in the owner's string map (inserting it if new) and moves the string into its value.
#include <ctype.h>

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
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

struct String_14007A040 : String_1400357E0
{
    void MoveFrom(String_1400357E0& tOther);   // 0x000000014007A040
};
// iblis: differs the verified MoveFrom takes a String_14007A040&; the same layout is viewed through its base here

struct String_140C2E2D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
struct Map_1400844F0;
struct String_1400844F0;
String_1400844F0* sub_00000001400844F0(Map_1400844F0* pMap, const String_140C2E2D0* pKey);   // 0x00000001400844F0

struct LocalString_1413181D0 : String_1400357E0
{
    LocalString_1413181D0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~LocalString_1413181D0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Owner_1413181D0
{
    char _unk0x00[0xD0];
    Map_1400844F0* tValues[1];              // 0xD0: the map itself starts here
};

struct Entry_1413181D0
{
    char _unk0x00[0x68];
    Owner_1413181D0* pOwner;                // 0x68
    char _unk0x70[8];
    String_140C2E2D0 tName;                 // 0x78
};

struct Setter_1413181D0
{
    char _unk0x00[0x18];
    Entry_1413181D0* pEntry;                // 0x18

    int sub_00000001413181D0(const char* pText, unsigned long long nLength);
};

// 0x00000001413181D0
int Setter_1413181D0::sub_00000001413181D0(const char* pText, unsigned long long nLength)
{
    Entry_1413181D0* p = pEntry;
    LocalString_1413181D0 tValue(pText, nLength);
    Map_1400844F0* pMap = (Map_1400844F0*)p->pOwner->tValues;
    String_140C2E2D0* pName = &p->tName;
    char* pEnd = pName->pData + pName->nSize;
    for (char* pc = pName->pData; pc != pEnd; ++pc)
        *pc = (char)tolower((unsigned char)*pc);
    String_14007A040* pValue = (String_14007A040*)sub_00000001400844F0(pMap, pName);
    pValue->MoveFrom(tValue);
    return 0;
}
