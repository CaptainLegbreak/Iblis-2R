// iblis: std:c++17
struct IMemory_1408A9550
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0
struct Element_1408A9920;
struct Element_1408A9980;
struct Item_1408A9420
{
    char a[0x80];
};
void sub_00000001408A9920(Element_1408A9920* pFirst, Element_1408A9920* pLast);   // 0x00000001408A9920
Element_1408A9980* sub_00000001408A9980(Element_1408A9980* pFirst, Element_1408A9980* pLast, Element_1408A9980* pTo);   // 0x00000001408A9980
typedef Element_1408A9920* Destroyed;
typedef Element_1408A9980* Assigned;
Item_1408A9420* sub_00000001408A9A10(const Item_1408A9420* pFirst, const Item_1408A9420* pLast, Item_1408A9420* pTo);   // 0x00000001408A9A10

struct Vector_1408A9550
{
    Item_1408A9420* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1408A9550*>((IMemory_1408A9550**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    __forceinline void FreeData()
    {
        if (!bNotOwned)
        {
            if (pData)
                reinterpret_cast<IMemory_1408A9550*>((IMemory_1408A9550**)&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
    Vector_1408A9550& operator=(const Vector_1408A9550& tOther);
};

// 0x00000001408A9550
Vector_1408A9550& Vector_1408A9550::operator=(const Vector_1408A9550& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Item_1408A9420* pEnd = reinterpret_cast<Item_1408A9420*>(sub_00000001408A9980(reinterpret_cast<Assigned>(tOther.pData), reinterpret_cast<Assigned>(tOther.pData + tOther.nSize), reinterpret_cast<Assigned>(pData)));
            sub_00000001408A9920(reinterpret_cast<Destroyed>(pEnd), reinterpret_cast<Destroyed>(pData + nSize));
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Item_1408A9420* pEnd = reinterpret_cast<Item_1408A9420*>(sub_00000001408A9980(reinterpret_cast<Assigned>(tOther.pData), reinterpret_cast<Assigned>(tOther.pData + nSize), reinterpret_cast<Assigned>(pData)));
            sub_00000001408A9A10(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            sub_00000001408A9920(reinterpret_cast<Destroyed>(pData), reinterpret_cast<Destroyed>(pData + nSize));
            FreeData();
            Item_1408A9420* pNew = static_cast<Item_1408A9420*>(Allocate(tOther.nSize * sizeof(Item_1408A9420), 8));
            sub_00000001408A9A10(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            const unsigned long long nNew = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *reinterpret_cast<unsigned long long*>(&reinterpret_cast<unsigned long long*>(this)[2]) = nNew;
        }
    }
    return *this;
}
