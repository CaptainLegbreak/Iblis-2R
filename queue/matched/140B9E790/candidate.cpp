struct Object_140B99010;
void sub_0000000140B99010(Object_140B99010* pObject);   // 0x0000000140B99010

struct Item_140B9E790
{
    char aData[0xE8];
};
struct Ring_140B9E790;
struct Iterator_140B9E790
{
    Ring_140B9E790* pRing;
    unsigned long long nIndex;
};
// A ring of up to 100 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140B9E790
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140B9E790 aItems[101];           // 0x10

    __forceinline Iterator_140B9E790 Begin()
    {
        return Iterator_140B9E790{this, nHead};
    }
    __forceinline Iterator_140B9E790 End()
    {
        Iterator_140B9E790 it;
        it.pRing = this;
        it.nIndex = nTail;
        return it;
    }
    void Destroy();
};
__forceinline void DestroyRange_140B9E790(const Iterator_140B9E790& tFirst, const Iterator_140B9E790& tLast)
{
    Iterator_140B9E790 itEnd = tLast;
    Iterator_140B9E790 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_0000000140B99010(reinterpret_cast<Object_140B99010*>(&it.pRing->aItems[it.nIndex]));
        ++it.nIndex;
        if (it.nIndex == 101)
            it.nIndex = 0;
    }
}

// Destroys the items of a ring, from its first to its last.
// 0x0000000140B9E790
void Ring_140B9E790::Destroy()
{
    DestroyRange_140B9E790(Begin(), End());
}
