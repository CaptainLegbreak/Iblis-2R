typedef unsigned long long size_t;
void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00

// An MSVC std::deque of pointers (two per block).
struct Deque_141535D60
{
    void* unk00;                            // 0x00
    void*** ppMap;                          // 0x08
    size_t nMapSize;                        // 0x10
    size_t nOffset;                         // 0x18
    size_t nSize;                           // 0x20

    void GrowMap(size_t nCount);   // 0x0000000141535F90
    void PushBack(void* const& pValue);
};

// std::deque::push_back: grows the map when the back block is full, makes the block if needed, then stores the value.
// 0x0000000141535D60
void Deque_141535D60::PushBack(void* const& pValue)
{
    if ((nOffset + nSize) % 2 == 0 && nMapSize <= (nSize + 2) / 2)
        GrowMap(1);
    nOffset &= nMapSize * 2 - 1;
    size_t nNewOffset = nOffset + nSize;
    size_t nBlock = (nNewOffset / 2) & (nMapSize - 1);
    if (ppMap[nBlock] == nullptr)
        ppMap[nBlock] = (void**)sub_00000001407C3B00(2 * sizeof(void*));
    ppMap[nBlock][nNewOffset % 2] = pValue;
    ++nSize;
}
