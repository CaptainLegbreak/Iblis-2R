#include <new>

struct Member38_14057E040;
void sub_000000014057ED20(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057ED20

// Owns an object (released through 0x14091E930).
struct Owned_1405BB9A0
{
    void* pObject;

    Owned_1405BB9A0(Owned_1405BB9A0&& tRight) : pObject(tRight.pObject) { tRight.pObject = nullptr; }
};

struct Pair_1405BB9A0
{
    long long nFirst;
    long long nSecond;
};

// Two pointers that move together.
struct Member20_1405BB9A0
{
    void* pFirst;
    void* pSecond;

    Member20_1405BB9A0(Member20_1405BB9A0&& tRight) : pFirst(tRight.pFirst), pSecond(tRight.pSecond)
    {
        tRight.pFirst = nullptr;
        tRight.pSecond = nullptr;
    }
};

struct Element_1405BB9A0
{
    char _unk0x00[0x10];
};

// Array of 0x10-byte elements with room for 8 inside; it owns its storage unless the capacity is negative.
struct Array_1405BB9A0
{
    Element_1405BB9A0* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    Element_1405BB9A0 aInline[8];   // 0x18

    Array_1405BB9A0(Array_1405BB9A0&& tRight)
    {
        pData = aInline;
        nCount = 0;
        nCapacity = (long long)0x8000000000000008ull;
        sub_000000014057ED20(reinterpret_cast<Member38_14057E040*>(this), reinterpret_cast<Member38_14057E040*>(&tRight));
    }
};

// The 0xD0-byte record of 0x14057E040.
struct Record_1405BB9A0
{
    int nId;                                    // 0x00
    Owned_1405BB9A0 tOwned;                     // 0x08
    Pair_1405BB9A0 tPair;                       // 0x10
    Member20_1405BB9A0 tFirst;                  // 0x20
    void* pValue;                               // 0x30
    Array_1405BB9A0 tSecond;                    // 0x38

    Record_1405BB9A0(Record_1405BB9A0&& tRight)
        : nId(tRight.nId), tOwned(static_cast<Owned_1405BB9A0&&>(tRight.tOwned)), tPair(tRight.tPair),
          tFirst(static_cast<Member20_1405BB9A0&&>(tRight.tFirst)), pValue(tRight.pValue),
          tSecond(static_cast<Array_1405BB9A0&&>(tRight.tSecond))
    {
    }
};

// Constructs records one after another, as std::_Uninitialized_backout does.
struct Backout_1405BB9A0
{
    Record_1405BB9A0* pFirst;
    Record_1405BB9A0* pLast;

    explicit Backout_1405BB9A0(Record_1405BB9A0* pDest) : pFirst(pDest), pLast(pDest) {}
    void EmplaceBack(Record_1405BB9A0&& tValue)
    {
        new (pLast) Record_1405BB9A0(static_cast<Record_1405BB9A0&&>(tValue));
        ++pLast;
    }
    Record_1405BB9A0* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Moves [pFirst, pLast) into the raw storage at pDest; returns the end of the moved records.
// 0x00000001405BB9A0
Record_1405BB9A0* sub_00000001405BB9A0(void* pAllocator, Record_1405BB9A0* pFirst, Record_1405BB9A0* pLast, Record_1405BB9A0* pDest)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pFirst, pLast, pDest]() mutable -> Record_1405BB9A0*
    {
        auto& pLast2 = pLast;
        for (; pFirst != pLast2; ++pFirst)
        {
            new (pDest) Record_1405BB9A0(static_cast<Record_1405BB9A0&&>(*pFirst));
            ++pDest;
        }
        return pDest;
    }();
}
