struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Item_1405F2840
{
    char aData[0x2E8];
};
struct Ring_1405F2840;
struct Iterator_1405F2840
{
    Ring_1405F2840* pRing;
    unsigned long long nIndex;
};
// A ring of up to 18 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_1405F2840
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F2840 aItems[19];           // 0x10

    __forceinline Iterator_1405F2840 Begin()
    {
        return Iterator_1405F2840{this, nHead};
    }
    __forceinline Iterator_1405F2840 End()
    {
        Iterator_1405F2840 it;
        it.pRing = this;
        it.nIndex = nTail;
        return it;
    }
    void Destroy();
};
__forceinline void DestroyRange_1405F2840(const Iterator_1405F2840& tFirst, const Iterator_1405F2840& tLast)
{
    Iterator_1405F2840 itEnd = tLast;
    Iterator_1405F2840 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(&it.pRing->aItems[it.nIndex]));
        ++it.nIndex;
        if (it.nIndex == 19)
            it.nIndex = 0;
    }
}

// Destroys the items of a ring, from its first to its last.
// 0x00000001405F2840
void Ring_1405F2840::Destroy()
{
    DestroyRange_1405F2840(Begin(), End());
}
