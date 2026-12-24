// Constructs 16 empty two-pointer entries in place (each placement-new checks its address first).
#include <new>

struct Entry_140E87B50
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    Entry_140E87B50() : pFirst(nullptr), pSecond(nullptr) {}
};

// 0x0000000140E87B50
void sub_0000000140E87B50(Entry_140E87B50* pEntries)
{
    for (int i = 0; i < 16; ++i)
    {
        Entry_140E87B50* pEntry = &pEntries[i];
        if (pEntry)
            new (pEntry) Entry_140E87B50();
    }
}
