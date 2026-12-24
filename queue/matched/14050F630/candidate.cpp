// 0x000000014050F630  lane 2r-djd1
// Move-assigns a record: plain fields are copied, the owned object at +0x08 is
// released and taken over, and the members at +0x20 and +0x38 move themselves.

void Release(void* pOwned);   // 0x00000001408AD340
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

// Owns an object released through Release.
struct Owned_14050F630
{
    void* pObject;

    Owned_14050F630& operator=(Owned_14050F630&& tRight)
    {
        if (pObject)
            Release(pObject);
        pObject = tRight.pObject;
        tRight.pObject = nullptr;
        return *this;
    }
};

struct Pair_14050F630
{
    long long nFirst;
    long long nSecond;
};

struct SharedPtr_1400869B0
{
    char aData[0x10];
};

struct Member38_14050F630
{
    char aData[0x10];
};

// Move-assign each member (both are separate functions, likely the members' own operator=).
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
Member38_14050F630* sub_0000000140510D30(Member38_14050F630* pThis, Member38_14050F630* pRight);   // 0x0000000140510D30

struct Record_14050F630
{
    int nId;                                    // 0x00
    Owned_14050F630 tOwned;                     // 0x08
    Pair_14050F630 tPair;                       // 0x10
    SharedPtr_1400869B0 tFirst;                  // 0x20
    void* pValue;                               // 0x30
    Member38_14050F630 tSecond;                 // 0x38

    Record_14050F630& operator=(Record_14050F630&& tRight);
};

// 0x000000014050F630
Record_14050F630& Record_14050F630::operator=(Record_14050F630&& tRight)
{
    nId = tRight.nId;
    tOwned = static_cast<Owned_14050F630&&>(tRight.tOwned);
    tPair = tRight.tPair;
    sub_00000001400869B0(&tFirst, &tRight.tFirst);
    pValue = tRight.pValue;
    sub_0000000140510D30(&tSecond, &tRight.tSecond);
    return *this;
}
