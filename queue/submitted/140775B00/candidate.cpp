#include <intrin.h>
#include <new>
#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }

inline void* Alloc_140775B00(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140775B00(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// One entry of the pool: a shared object and a number.
struct Entry_140775B00
{
    void* pShared;              // 0x00
    unsigned int nValue;        // 0x08

    __forceinline Entry_140775B00() : pShared(nullptr), nValue(0) {}
};
struct Array_140775B00
{
    Entry_140775B00** ppItems;          // 0x00
    Entry_140775B00** ppOld;            // 0x08: the table before the last growth, for readers that still use it
    unsigned int nCount;        // 0x10
    unsigned int nCapacity;     // 0x14

    __forceinline bool Append(Entry_140775B00* pBlock)
    {
        if (nCount >= nCapacity)
        {
            const unsigned int nNew = nCount + 128;
            Entry_140775B00** ppNew = static_cast<Entry_140775B00**>(Alloc_140775B00(nNew * sizeof(void*), 8));
            if (!ppNew)
                return false;
            if (ppItems)
                memcpy(ppNew, ppItems, nCount * sizeof(void*));
            Entry_140775B00** const ppPrevious = ppItems;
            Entry_140775B00** const ppFree = ppOld;
            ppItems = ppNew;
            if (ppFree)
                Free_140775B00(ppFree);
            ppOld = ppPrevious;
            nCapacity = nNew;
        }
        ppItems[nCount] = pBlock;
        ++nCount;
        return true;
    }
    bool Reserve(unsigned int nEntries);
};

// Adds blocks of 128 empty entries until there is room for nEntries.
// 0x0000000140775B00
bool Array_140775B00::Reserve(unsigned int nEntries)
{
    const unsigned int nBlocks = (nEntries + 127) >> 7;
    while (nCount < nBlocks)
    {
        Entry_140775B00* const pBlock = static_cast<Entry_140775B00*>(Alloc_140775B00(128 * sizeof(Entry_140775B00), 8));
        if (!pBlock)
            return false;
        if (!Append(pBlock))
        {
            Free_140775B00(pBlock);
            return false;
        }
        for (unsigned int i = 0; i < 128; i += 32)
        {
            new (&pBlock[i], Place()) Entry_140775B00();
            new (&pBlock[i + 1], Place()) Entry_140775B00();
            new (&pBlock[i + 2], Place()) Entry_140775B00();
            new (&pBlock[i + 3], Place()) Entry_140775B00();
            new (&pBlock[i + 4], Place()) Entry_140775B00();
            new (&pBlock[i + 5], Place()) Entry_140775B00();
            new (&pBlock[i + 6], Place()) Entry_140775B00();
            new (&pBlock[i + 7], Place()) Entry_140775B00();
            new (&pBlock[i + 8], Place()) Entry_140775B00();
            new (&pBlock[i + 9], Place()) Entry_140775B00();
            new (&pBlock[i + 10], Place()) Entry_140775B00();
            new (&pBlock[i + 11], Place()) Entry_140775B00();
            new (&pBlock[i + 12], Place()) Entry_140775B00();
            new (&pBlock[i + 13], Place()) Entry_140775B00();
            new (&pBlock[i + 14], Place()) Entry_140775B00();
            new (&pBlock[i + 15], Place()) Entry_140775B00();
            new (&pBlock[i + 16], Place()) Entry_140775B00();
            new (&pBlock[i + 17], Place()) Entry_140775B00();
            new (&pBlock[i + 18], Place()) Entry_140775B00();
            new (&pBlock[i + 19], Place()) Entry_140775B00();
            new (&pBlock[i + 20], Place()) Entry_140775B00();
            new (&pBlock[i + 21], Place()) Entry_140775B00();
            new (&pBlock[i + 22], Place()) Entry_140775B00();
            new (&pBlock[i + 23], Place()) Entry_140775B00();
            new (&pBlock[i + 24], Place()) Entry_140775B00();
            new (&pBlock[i + 25], Place()) Entry_140775B00();
            new (&pBlock[i + 26], Place()) Entry_140775B00();
            new (&pBlock[i + 27], Place()) Entry_140775B00();
            new (&pBlock[i + 28], Place()) Entry_140775B00();
            new (&pBlock[i + 29], Place()) Entry_140775B00();
            new (&pBlock[i + 30], Place()) Entry_140775B00();
            new (&pBlock[i + 31], Place()) Entry_140775B00();
        }
    }
    return true;
}
