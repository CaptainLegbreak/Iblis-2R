struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Item_1405F2500
{
    char aData[0x2E8];
};
struct Ring_1405F2500;
struct Iterator_1405F2500
{
    Ring_1405F2500* pRing;
    unsigned long long nIndex;
};
// A ring of up to 1024 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_1405F2500
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F2500 aItems[1025];           // 0x10

    __forceinline Iterator_1405F2500 Begin()
    {
        return Iterator_1405F2500{this, nHead};
    }
    __forceinline Iterator_1405F2500 End()
    {
        Iterator_1405F2500 it;
        it.pRing = this;
        it.nIndex = nTail;
        return it;
    }
    void Destroy();
};
__forceinline void DestroyRange_1405F2500(const Iterator_1405F2500& tFirst, const Iterator_1405F2500& tLast)
{
    Iterator_1405F2500 itEnd = tLast;
    Iterator_1405F2500 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(&it.pRing->aItems[it.nIndex]));
        ++it.nIndex;
        if (it.nIndex == 1025)
            it.nIndex = 0;
    }
}

// Destroys the items of a ring, from its first to its last.
// 0x00000001405F2500
void Ring_1405F2500::Destroy()
{
    DestroyRange_1405F2500(Begin(), End());
}
