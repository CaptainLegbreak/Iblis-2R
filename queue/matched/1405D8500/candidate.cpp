extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1405D8500
{
    char unk0x00[0x0C];
    long volatile nRefCount;                    // 0x0C
};

struct Ref_1405D8500
{
    Shared_1405D8500* pShared;

    Ref_1405D8500(const Ref_1405D8500& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
};

struct Pair_1405D8500
{
    float fX;
    float fY;
};

struct Quad_1405D8500
{
    float aValues[4];
};

// A description record holding a counted reference.
struct Record_1405D8500
{
    int n00;                                    // 0x00
    Pair_1405D8500 tPair04;                     // 0x04
    int n0C;                                    // 0x0C
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_1405D8500 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_1405D8500 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_1405D8500 tRef;                         // 0x50
    int n58;                                    // 0x58

    Record_1405D8500(const Record_1405D8500& other);
};

// Copy constructor: copies every field and takes another reference on the shared object.
// 0x00000001405D8500
Record_1405D8500::Record_1405D8500(const Record_1405D8500& other) = default;
