#include <new>

struct String_000000014005D040
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity;                      // +0x10
    char aBuffer[0x10];                                // +0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct Entry_140BA6390
{
    String_000000014005D040 tFirst;                    // +0x00
    String_000000014005D040 tSecond;                   // +0x28
    unsigned long long n50;                            // +0x50
    int n58;                                           // +0x58
    unsigned long long n60;                            // +0x60
    unsigned short n68;                                // +0x68
    int n6C;                                           // +0x6C
    int n70;                                           // +0x70
    unsigned long long n78;                            // +0x78

    Entry_140BA6390(Entry_140BA6390&&) = default;
};

// Moves the entries in [pFirst, pLast) to the storage at pTo; returns the end of the moved ones.
// 0x0000000140BA6390
Entry_140BA6390* sub_0000000140BA6390(Entry_140BA6390* pFirst, Entry_140BA6390* pLast, Entry_140BA6390* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        new (pTo) Entry_140BA6390(static_cast<Entry_140BA6390&&>(*pFirst));
    return pTo;
}
