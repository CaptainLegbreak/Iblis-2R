// An EnTT-style sparse set of 32-bit entities (20-bit index, 0xFFFFF is null) with 256-entry sparse pages.
struct PackedVector_1405F7A50
{
    unsigned int* pBegin;           // 0x00
    unsigned int* pEnd;             // 0x08
    unsigned int* pCapacity;        // 0x10

    unsigned int& back() { return pEnd[-1]; }
    void pop_back() { --pEnd; }
};

// Iterates the packed array backwards; offset counts the elements still ahead.
struct Iterator_1405F7A50
{
    const PackedVector_1405F7A50* pPacked;  // 0x00
    long long nOffset;                      // 0x08

    unsigned int operator*() const { return pPacked->pBegin[nOffset - 1]; }
    Iterator_1405F7A50& operator++() { --nOffset; return *this; }
    bool operator!=(const Iterator_1405F7A50& t) const { return t.nOffset != nOffset; }
    long long operator-(const Iterator_1405F7A50& t) const { return t.nOffset - nOffset; }
};

struct SparseSet_1405F7A50
{
    virtual void Slot0();
    virtual void OnPop();           // 0x08

    unsigned int** pSparse;         // 0x08
    char unk0x10[0x10];
    PackedVector_1405F7A50 tPacked; // 0x20

    unsigned int& SparseRef(unsigned int nEntity) const
    {
        return pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    long long Size() const { return tPacked.pEnd - tPacked.pBegin; }
    void Erase(Iterator_1405F7A50 tFirst, Iterator_1405F7A50 tLast);
};

void sub_00000001401B6160(SparseSet_1405F7A50* pSet);   // 0x00000001401B6160

template<typename It>
inline long long Distance_1405F7A50(It tFirst, It tLast)
{
    return tLast - tFirst;
}

// Removes the entities in [tFirst, tLast); a range that covers the whole set is cleared at once.
// 0x00000001405F7A50
void SparseSet_1405F7A50::Erase(Iterator_1405F7A50 tFirst, Iterator_1405F7A50 tLast)
{
    if (Distance_1405F7A50(tFirst, tLast) == Size())
    {
        sub_00000001401B6160(this);
        return;
    }
    for (; tFirst != tLast; ++tFirst)
    {
        unsigned int& nSelf = SparseRef(*tFirst);
        const unsigned int nEntity = nSelf;
        const unsigned int nBack = tPacked.pEnd[-1];
        SparseRef(nBack) = nEntity;
        tPacked.pBegin[nEntity] = nBack;
        nSelf = 0xFFFFF;
        tPacked.pop_back();
        OnPop();
    }
}
