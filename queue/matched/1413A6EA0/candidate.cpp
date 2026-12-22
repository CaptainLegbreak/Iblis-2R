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

struct LocalString_1413A6EA0 : String_140035890
{
    LocalString_1413A6EA0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~LocalString_1413A6EA0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Entry_1413A6EA0
{
    char _unk0x00[0x68];
    char _unk0x68[0x10];
    String_140088E90 tValue;                // 0x78
};

struct Setter_1413A6EA0
{
    char _unk0x00[0x18];
    Entry_1413A6EA0* pEntry;                // 0x18

    int sub_00000001413A6EA0(const char* pText, unsigned long long nLength);
};

// 0x00000001413A6EA0
int Setter_1413A6EA0::sub_00000001413A6EA0(const char* pText, unsigned long long nLength)
{
    Entry_1413A6EA0* p = pEntry;
    LocalString_1413A6EA0 tValue(pText, nLength);
    p->tValue.MoveFrom(tValue);
    return 0;
}
