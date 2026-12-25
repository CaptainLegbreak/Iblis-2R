struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pObject);   // 0x0000000140B89DF0

struct Item_140B9EAA0
{
    char aData[0xF0];
};
struct Ring_140B9EAA0;
struct Iterator_140B9EAA0
{
    Ring_140B9EAA0* pRing;
    unsigned long long nIndex;
};
// A ring of up to 16 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140B9EAA0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140B9EAA0 aItems[17];           // 0x10

    __forceinline Iterator_140B9EAA0 Begin()
    {
        return Iterator_140B9EAA0{this, nHead};
    }
    __forceinline Iterator_140B9EAA0 End()
    {
        Iterator_140B9EAA0 it;
        it.pRing = this;
        it.nIndex = nTail;
        return it;
    }
    void Destroy();
};
__forceinline void DestroyRange_140B9EAA0(const Iterator_140B9EAA0& tFirst, const Iterator_140B9EAA0& tLast)
{
    Iterator_140B9EAA0 itEnd = tLast;
    Iterator_140B9EAA0 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B89DF0(reinterpret_cast<Object_140B89DF0*>(&it.pRing->aItems[it.nIndex]));
        ++it.nIndex;
        if (it.nIndex == 17)
            it.nIndex = 0;
    }
}

// Destroys the items of a ring, from its first to its last.
// 0x0000000140B9EAA0
void Ring_140B9EAA0::Destroy()
{
    DestroyRange_140B9EAA0(Begin(), End());
}
