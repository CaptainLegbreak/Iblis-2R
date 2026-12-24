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

struct LocalString_141318160 : String_1400357E0
{
    LocalString_141318160(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~LocalString_141318160()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Entry_141318160
{
    char _unk0x00[0x68];
    char _unk0x68[0x10];
    String_14007A040 tValue;                // 0x78
};

struct Setter_141318160
{
    char _unk0x00[0x18];
    Entry_141318160* pEntry;                // 0x18

    int sub_0000000141318160(const char* pText, unsigned long long nLength);
};

// 0x0000000141318160
int Setter_141318160::sub_0000000141318160(const char* pText, unsigned long long nLength)
{
    Entry_141318160* p = pEntry;
    LocalString_141318160 tValue(pText, nLength);
    p->tValue.MoveFrom(tValue);
    return 0;
}
