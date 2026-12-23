// 0x000000014057E040  lane 2r-djd1
// Move-assigns a record: plain fields are copied, the owned object at +0x08 is
// released and taken over, and the members at +0x20 and +0x38 move themselves.

void Release(void* pOwned);   // 0x000000014091E930
// iblis: differs releases the object passed in rcx; the tree declares it with no parameters

// Owns an object released through Release.
struct Owned_14057E040
{
    void* pObject;

    Owned_14057E040& operator=(Owned_14057E040&& tRight)
    {
        if (pObject)
            Release(pObject);
        pObject = tRight.pObject;
        tRight.pObject = nullptr;
        return *this;
    }
};

struct Pair_14057E040
{
    long long nFirst;
    long long nSecond;
};

struct SharedPtr_140097000
{
    char aData[0x10];
};

struct Member38_14057E040
{
    char aData[0x10];
};

// Move-assign each member (both are separate functions, likely the members' own operator=).
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
Member38_14057E040* sub_000000014057F740(Member38_14057E040* pThis, Member38_14057E040* pRight);   // 0x000000014057F740

struct Record_14057E040
{
    int nId;                                    // 0x00
    Owned_14057E040 tOwned;                     // 0x08
    Pair_14057E040 tPair;                       // 0x10
    SharedPtr_140097000 tFirst;                  // 0x20
    void* pValue;                               // 0x30
    Member38_14057E040 tSecond;                 // 0x38

    Record_14057E040& operator=(Record_14057E040&& tRight);
};

// 0x000000014057E040
Record_14057E040& Record_14057E040::operator=(Record_14057E040&& tRight)
{
    nId = tRight.nId;
    tOwned = static_cast<Owned_14057E040&&>(tRight.tOwned);
    tPair = tRight.tPair;
    sub_0000000140097000(&tFirst, &tRight.tFirst);
    pValue = tRight.pValue;
    sub_000000014057F740(&tSecond, &tRight.tSecond);
    return *this;
}
