// Constructs 16 empty two-pointer entries in place (each placement-new checks its address first).
#include <new>

struct Entry_140F0BE80
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    Entry_140F0BE80() : pFirst(nullptr), pSecond(nullptr) {}
};

// 0x0000000140F0BE80
void sub_0000000140F0BE80(Entry_140F0BE80* pEntries)
{
    for (int i = 0; i < 16; ++i)
    {
        Entry_140F0BE80* pEntry = &pEntries[i];
        if (pEntry)
            new (pEntry) Entry_140F0BE80();
    }
}
