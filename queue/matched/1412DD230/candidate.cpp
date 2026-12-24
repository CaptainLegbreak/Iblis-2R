typedef unsigned long long size_t;
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// An MSVC std::string (small-string buffer of 16).
struct String_1412DD230
{
    union
    {
        char aBuf[16];
        char* pPtr;
    };
    size_t nSize;                           // 0x10
    size_t nRes;                            // 0x18

    ~String_1412DD230()
    {
        if (nRes >= 16)
            sub_0000000140752EC0(pPtr, nRes + 1);
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
};

struct Entry_1412DD230
{
    char unk00[0x18];
    String_1412DD230 tName;                 // 0x18
    char unk38[0x08];
};

// An MSVC std::deque of 0x40-byte entries (one entry per block).
struct Deque_1412DD230
{
    void* unk00;                            // 0x00
    Entry_1412DD230** ppMap;                // 0x08
    size_t nMapSize;                        // 0x10
    size_t nOffset;                         // 0x18
    size_t nSize;                           // 0x20

    void PopBack()
    {
        size_t nBlock = (nOffset + nSize - 1) & (nMapSize - 1);
        ppMap[nBlock]->~Entry_1412DD230();
        if (--nSize == 0)
            nOffset = 0;
    }
};

// Empties the deque: destroys every entry from the back, frees each block and the map, and leaves it empty.
// 0x00000001412DD230
void sub_00000001412DD230(Deque_1412DD230* pDeque)
{
    while (pDeque->nSize)
        pDeque->PopBack();
    for (size_t nBlock = pDeque->nMapSize; nBlock > 0;)
    {
        --nBlock;
        if (pDeque->ppMap[nBlock])
            sub_0000000140752EC0(pDeque->ppMap[nBlock], sizeof(Entry_1412DD230));
    }
    if (pDeque->ppMap)
        sub_0000000140752EC0(pDeque->ppMap, pDeque->nMapSize * sizeof(Entry_1412DD230*));
    pDeque->nMapSize = 0;
    pDeque->ppMap = 0;
}
