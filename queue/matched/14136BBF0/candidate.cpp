typedef unsigned long long size_t;
void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// An MSVC std::string (small-string buffer of 16).
struct String_14136BBF0
{
    union
    {
        char aBuf[16];
        char* pPtr;
    };
    size_t nSize;                           // 0x10
    size_t nRes;                            // 0x18

    ~String_14136BBF0()
    {
        if (nRes >= 16)
            sub_00000001407C3A90(pPtr, nRes + 1);
        nSize = 0;
        nRes = 15;
        aBuf[0] = 0;
    }
};

struct Entry_14136BBF0
{
    char unk00[0x18];
    String_14136BBF0 tName;                 // 0x18
    char unk38[0x08];
};

// An MSVC std::deque of 0x40-byte entries (one entry per block).
struct Deque_14136BBF0
{
    void* unk00;                            // 0x00
    Entry_14136BBF0** ppMap;                // 0x08
    size_t nMapSize;                        // 0x10
    size_t nOffset;                         // 0x18
    size_t nSize;                           // 0x20

    void PopBack()
    {
        size_t nBlock = (nOffset + nSize - 1) & (nMapSize - 1);
        ppMap[nBlock]->~Entry_14136BBF0();
        if (--nSize == 0)
            nOffset = 0;
    }
};

// Empties the deque: destroys every entry from the back, frees each block and the map, and leaves it empty.
// 0x000000014136BBF0
void sub_000000014136BBF0(Deque_14136BBF0* pDeque)
{
    while (pDeque->nSize)
        pDeque->PopBack();
    for (size_t nBlock = pDeque->nMapSize; nBlock > 0;)
    {
        --nBlock;
        if (pDeque->ppMap[nBlock])
            sub_00000001407C3A90(pDeque->ppMap[nBlock], sizeof(Entry_14136BBF0));
    }
    if (pDeque->ppMap)
        sub_00000001407C3A90(pDeque->ppMap, pDeque->nMapSize * sizeof(Entry_14136BBF0*));
    pDeque->nMapSize = 0;
    pDeque->ppMap = 0;
}
