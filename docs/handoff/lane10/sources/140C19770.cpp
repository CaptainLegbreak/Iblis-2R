struct Object_140C04870;
void sub_0000000140C04870(Object_140C04870* pThis);   // 0x0000000140C04870

struct Entry_140C19770
{
    char aData[0xF0];
};

// A ring of up to 16 entries: one slot always stays empty.
struct Ring_140C19770
{
    unsigned long long nFirst;                         // +0x00
    unsigned long long nLast;                          // +0x08
    Entry_140C19770 aEntries[0x11];                    // +0x10

    struct Iterator
    {
        Ring_140C19770* pRing;                         // +0x00
        unsigned long long nAt;                        // +0x08

        Iterator(Ring_140C19770* pNewRing, unsigned long long nNewAt) : pRing(pNewRing), nAt(nNewAt) {}
        bool operator!=(const Iterator& t) const { return nAt != t.nAt; }
        Entry_140C19770& operator*() const { return pRing->aEntries[nAt]; }
        Iterator& operator++()
        {
            nAt = nAt + 1 == 0x11 ? 0 : nAt + 1;
            return *this;
        }
    };

    Iterator begin() { return Iterator(this, nFirst); }
    Iterator end() { return Iterator(this, nLast); }
    void Destroy();
};

// Destroys the ring's entries.
// 0x0000000140C19770
void Ring_140C19770::Destroy()
{
    for (Entry_140C19770& tEntry : *this)
        sub_0000000140C04870(reinterpret_cast<Object_140C04870*>(&tEntry));
}
