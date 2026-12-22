#include <new>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

typedef void* Entry_140C52210;

// The comparison held by the callable: 2 when the first argument sorts after the second, 1 when they are equal.
struct Comparer_140C50DD0
{
    virtual void Destroy(int nFlags);
    virtual int Compare(Entry_140C52210* pLeft, Entry_140C52210* pRight);
};

// A tagged small-buffer callable: the object is inline, or on the heap when bit 0 is set.
struct Payload_1413832F0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
    ~Payload_1413832F0()
    {
        if (Comparer_140C50DD0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
    Comparer_140C50DD0* Get()
    {
        return tTagged.bHeap ? (Comparer_140C50DD0*)(tTagged.nValue & ~1ull) : (Comparer_140C50DD0*)&tTagged;
    }
    int operator()(Entry_140C52210& tLeft, Entry_140C52210 tRight) { return Get()->Compare(&tLeft, &tRight); }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140C52210
{
    Entry_140C52210* pFirst;                // 0x00
    Entry_140C52210* pAssign;               // 0x08
    Entry_140C52210* pLast;                 // 0x10
};

struct Vector_140C52210
{
    Entry_140C52210* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140C52210 InsertGap(Entry_140C52210* pPosition);   // 0x0000000140C52210

    __forceinline void Insert(Entry_140C52210* pPosition, const Entry_140C52210& tValue)
    {
        Gap_140C52210 tGap = InsertGap(pPosition);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Entry_140C52210(tValue);
        else
            *tGap.pFirst = tValue;
    }
};

struct Position_140C50DD0
{
    unsigned long long nIndex;
    bool bFound;
};

// Finds the first element equal to the value, or where to insert it.
__forceinline Position_140C50DD0 Find_140C50DD0(Vector_140C52210* pVector, Entry_140C52210& tValue, Payload_1413832F0 tCompare)
{
    unsigned long long nLow = 0;
    unsigned long long nHigh = pVector->nSize;
    unsigned long long nIndex = 0;
    bool bFound = false;
    while (nLow != nHigh)
    {
        unsigned long long nMiddle = (nLow + nHigh) / 2;
        int nOrder = tCompare(tValue, pVector->pData[nMiddle]);
        if (nOrder == 2)
        {
            nLow = nMiddle + 1;
            nIndex = nLow;
        }
        else if (nOrder == 1)
        {
            bFound = true;
            nIndex = nMiddle;
            while (nIndex > 0 && tCompare(tValue, pVector->pData[nIndex - 1]) == 1)
                --nIndex;
            break;
        }
        else
            nHigh = nMiddle;
    }
    Position_140C50DD0 tPosition = { nIndex, bFound };
    return tPosition;
}

// Inserts a value into the sorted vector unless an equal one is there.
// 0x0000000140C50DD0
void sub_0000000140C50DD0(Entry_140C52210 tValue, Vector_140C52210* pVector, Payload_1413832F0 tCompare)
{
    Position_140C50DD0 tPosition = Find_140C50DD0(pVector, tValue, tCompare);
    if (!tPosition.bFound)
        pVector->Insert(pVector->pData + tPosition.nIndex, tValue);
}
