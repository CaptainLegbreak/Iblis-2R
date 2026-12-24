#include <new>

struct Member38_14050F630;
void sub_0000000140510310(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510310

// Owns an object (released through 0x1408AD340).
struct Owned_14054CED0
{
    void* pObject;

    Owned_14054CED0(Owned_14054CED0&& tRight) : pObject(tRight.pObject) { tRight.pObject = nullptr; }
};

struct Pair_14054CED0
{
    long long nFirst;
    long long nSecond;
};

// Two pointers that move together.
struct Member20_14054CED0
{
    void* pFirst;
    void* pSecond;

    Member20_14054CED0(Member20_14054CED0&& tRight) : pFirst(tRight.pFirst), pSecond(tRight.pSecond)
    {
        tRight.pFirst = nullptr;
        tRight.pSecond = nullptr;
    }
};

struct Element_14054CED0
{
    char _unk0x00[0x10];
};

// Array of 0x10-byte elements with room for 8 inside; it owns its storage unless the capacity is negative.
struct Array_14054CED0
{
    Element_14054CED0* pData;       // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    Element_14054CED0 aInline[8];   // 0x18

    Array_14054CED0(Array_14054CED0&& tRight)
    {
        pData = aInline;
        nCount = 0;
        nCapacity = (long long)0x8000000000000008ull;
        sub_0000000140510310(reinterpret_cast<Member38_14050F630*>(this), reinterpret_cast<Member38_14050F630*>(&tRight));
    }
};

// The 0xD0-byte record of 0x14050F630.
struct Record_14054CED0
{
    int nId;                                    // 0x00
    Owned_14054CED0 tOwned;                     // 0x08
    Pair_14054CED0 tPair;                       // 0x10
    Member20_14054CED0 tFirst;                  // 0x20
    void* pValue;                               // 0x30
    Array_14054CED0 tSecond;                    // 0x38

    Record_14054CED0(Record_14054CED0&& tRight)
        : nId(tRight.nId), tOwned(static_cast<Owned_14054CED0&&>(tRight.tOwned)), tPair(tRight.tPair),
          tFirst(static_cast<Member20_14054CED0&&>(tRight.tFirst)), pValue(tRight.pValue),
          tSecond(static_cast<Array_14054CED0&&>(tRight.tSecond))
    {
    }
};

// Constructs records one after another, as std::_Uninitialized_backout does.
struct Backout_14054CED0
{
    Record_14054CED0* pFirst;
    Record_14054CED0* pLast;

    explicit Backout_14054CED0(Record_14054CED0* pDest) : pFirst(pDest), pLast(pDest) {}
    void EmplaceBack(Record_14054CED0&& tValue)
    {
        new (pLast) Record_14054CED0(static_cast<Record_14054CED0&&>(tValue));
        ++pLast;
    }
    Record_14054CED0* Release()
    {
        pFirst = pLast;
        return pLast;
    }
};

// Moves [pFirst, pLast) into the raw storage at pDest; returns the end of the moved records.
// 0x000000014054CED0
Record_14054CED0* sub_000000014054CED0(void* pAllocator, Record_14054CED0* pFirst, Record_14054CED0* pLast, Record_14054CED0* pDest)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pFirst, pLast, pDest]() mutable -> Record_14054CED0*
    {
        auto& pLast2 = pLast;
        for (; pFirst != pLast2; ++pFirst)
        {
            new (pDest) Record_14054CED0(static_cast<Record_14054CED0&&>(*pFirst));
            ++pDest;
        }
        return pDest;
    }();
}
