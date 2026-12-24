// An EnTT-style sparse set of 32-bit entities (20-bit index, 0xFFFFF is null) with 256-entry sparse pages.
struct PackedVector_140588C20
{
    unsigned int* pBegin;           // 0x00
    unsigned int* pEnd;             // 0x08
    unsigned int* pCapacity;        // 0x10

    unsigned int& back() { return pEnd[-1]; }
    void pop_back() { --pEnd; }
};

// Iterates the packed array backwards; offset counts the elements still ahead.
struct Iterator_140588C20
{
    const PackedVector_140588C20* pPacked;  // 0x00
    long long nOffset;                      // 0x08

    unsigned int operator*() const { return pPacked->pBegin[nOffset - 1]; }
    Iterator_140588C20& operator++() { --nOffset; return *this; }
    bool operator!=(const Iterator_140588C20& t) const { return t.nOffset != nOffset; }
    long long operator-(const Iterator_140588C20& t) const { return t.nOffset - nOffset; }
};

struct Pool_140178810
{
    virtual void Slot0();
    virtual void OnPop();           // 0x08

    unsigned int** pSparse;         // 0x08
    char unk0x10[0x10];
    PackedVector_140588C20 tPacked; // 0x20

    unsigned int& SparseRef(unsigned int nEntity) const
    {
        return pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    long long Size() const { return tPacked.pEnd - tPacked.pBegin; }
    void Erase(Iterator_140588C20 tFirst, Iterator_140588C20 tLast);
};

void sub_0000000140178810(Pool_140178810* pPool);   // 0x0000000140178810

template<typename It>
inline long long Distance_140588C20(It tFirst, It tLast)
{
    return tLast - tFirst;
}

// Removes the entities in [tFirst, tLast); a range that covers the whole set is cleared at once.
// 0x0000000140588C20
void Pool_140178810::Erase(Iterator_140588C20 tFirst, Iterator_140588C20 tLast)
{
    if (Distance_140588C20(tFirst, tLast) == Size())
    {
        sub_0000000140178810(this);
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
