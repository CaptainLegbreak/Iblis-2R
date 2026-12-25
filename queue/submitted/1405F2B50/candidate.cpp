struct Object_1405E8EB0;
void sub_00000001405E8EB0(Object_1405E8EB0* pObject);   // 0x00000001405E8EB0

struct Item_1405F2B50
{
    char aData[0x2E8];
};
struct Ring_1405F2B50;
struct Iterator_1405F2B50
{
    Ring_1405F2B50* pRing;
    unsigned long long nIndex;
};
// A ring of up to 2 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_1405F2B50
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_1405F2B50 aItems[3];           // 0x10

    __forceinline Iterator_1405F2B50 Begin()
    {
        return Iterator_1405F2B50{this, nHead};
    }
    __forceinline Iterator_1405F2B50 End()
    {
        Iterator_1405F2B50 it;
        it.pRing = this;
        it.nIndex = nTail;
        return it;
    }
    void Destroy();
};
__forceinline void DestroyRange_1405F2B50(const Iterator_1405F2B50& tFirst, const Iterator_1405F2B50& tLast)
{
    Iterator_1405F2B50 itEnd = tLast;
    Iterator_1405F2B50 it = tFirst;
    while (it.nIndex != itEnd.nIndex)
    {
        sub_00000001405E8EB0(reinterpret_cast<Object_1405E8EB0*>(&it.pRing->aItems[it.nIndex]));
        ++it.nIndex;
        if (it.nIndex == 3)
            it.nIndex = 0;
    }
}

// Destroys the items of a ring, from its first to its last.
// 0x00000001405F2B50
void Ring_1405F2B50::Destroy()
{
    DestroyRange_1405F2B50(Begin(), End());
}
