#include <new>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

typedef void* Entry_140BD6DD0;

// The comparison held by the callable: 2 when the first argument sorts after the second, 1 when they are equal.
struct Comparer_140BD5990
{
    virtual void Destroy(int nFlags);
    virtual int Compare(Entry_140BD6DD0* pLeft, Entry_140BD6DD0* pRight);
};

// A tagged small-buffer callable: the object is inline, or on the heap when bit 0 is set.
struct Payload_1412F4B00
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
    ~Payload_1412F4B00()
    {
        if (Comparer_140BD5990* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
    Comparer_140BD5990* Get()
    {
        return tTagged.bHeap ? (Comparer_140BD5990*)(tTagged.nValue & ~1ull) : (Comparer_140BD5990*)&tTagged;
    }
    int operator()(Entry_140BD6DD0& tLeft, Entry_140BD6DD0 tRight) { return Get()->Compare(&tLeft, &tRight); }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140BD6DD0
{
    Entry_140BD6DD0* pFirst;                // 0x00
    Entry_140BD6DD0* pAssign;               // 0x08
    Entry_140BD6DD0* pLast;                 // 0x10
};

struct Vector_140BD6DD0
{
    Entry_140BD6DD0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140BD6DD0 InsertGap(Entry_140BD6DD0* pPosition);   // 0x0000000140BD6DD0

    __forceinline void Insert(Entry_140BD6DD0* pPosition, const Entry_140BD6DD0& tValue)
    {
        Gap_140BD6DD0 tGap = InsertGap(pPosition);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Entry_140BD6DD0(tValue);
        else
            *tGap.pFirst = tValue;
    }
};

struct Position_140BD5990
{
    unsigned long long nIndex;
    bool bFound;
};

// Finds the first element equal to the value, or where to insert it.
__forceinline Position_140BD5990 Find_140BD5990(Vector_140BD6DD0* pVector, Entry_140BD6DD0& tValue, Payload_1412F4B00 tCompare)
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
    Position_140BD5990 tPosition = { nIndex, bFound };
    return tPosition;
}

// Inserts a value into the sorted vector unless an equal one is there.
// 0x0000000140BD5990
void sub_0000000140BD5990(Entry_140BD6DD0 tValue, Vector_140BD6DD0* pVector, Payload_1412F4B00 tCompare)
{
    Position_140BD5990 tPosition = Find_140BD5990(pVector, tValue, tCompare);
    if (!tPosition.bFound)
        pVector->Insert(pVector->pData + tPosition.nIndex, tValue);
}
