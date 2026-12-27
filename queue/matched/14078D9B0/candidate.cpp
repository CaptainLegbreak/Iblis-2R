struct Item_14078D9B0;

struct Iterator_14078D9B0
{
    Item_14078D9B0** pp;
    Item_14078D9B0* operator*() const { return *pp; }
    Iterator_14078D9B0& operator++() { ++pp; return *this; }
    bool operator!=(const Iterator_14078D9B0& r) const { return pp != r.pp; }
};

struct Receiver_14078D9B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Add(Item_14078D9B0* pItem);   // 0x10
};

struct List_14078D9B0
{
    Item_14078D9B0** ppItems;               // 0x00
    unsigned int nCount;                    // 0x08

    Iterator_14078D9B0 begin() const { return { ppItems }; }
    Iterator_14078D9B0 end() const { return { ppItems + nCount }; }
};

// Hands every item of the list to the receiver, one at a time.
// 0x000000014078D9B0
void sub_000000014078D9B0(Receiver_14078D9B0* pReceiver, const List_14078D9B0* pList)
{
    for (Item_14078D9B0* pItem : *pList)
        pReceiver->Add(pItem);
}
