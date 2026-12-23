#include <new>

struct String_000000014005D060
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity;                      // +0x10
    char aBuffer[0x10];                                // +0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

struct Entry_140C21060
{
    String_000000014005D060 tFirst;                    // +0x00
    String_000000014005D060 tSecond;                   // +0x28
    unsigned long long n50;                            // +0x50
    int n58;                                           // +0x58
    unsigned long long n60;                            // +0x60
    unsigned short n68;                                // +0x68
    int n6C;                                           // +0x6C
    int n70;                                           // +0x70
    unsigned long long n78;                            // +0x78

    Entry_140C21060(Entry_140C21060&&) = default;
};

// Moves the entries in [pFirst, pLast) to the storage at pTo; returns the end of the moved ones.
// 0x0000000140C21060
Entry_140C21060* sub_0000000140C21060(Entry_140C21060* pFirst, Entry_140C21060* pLast, Entry_140C21060* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        new (pTo) Entry_140C21060(static_cast<Entry_140C21060&&>(*pFirst));
    return pTo;
}
