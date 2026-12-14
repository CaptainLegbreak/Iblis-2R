extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140647EB0
{
    char unk0x00[0x0C];
    long volatile nRefCount;                    // 0x0C
};

struct Ref_140647EB0
{
    Shared_140647EB0* pShared;

    Ref_140647EB0(const Ref_140647EB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
};

struct Pair_140647EB0
{
    float fX;
    float fY;
};

struct Quad_140647EB0
{
    float aValues[4];
};

// A description record holding a counted reference.
struct Record_140647EB0
{
    int n00;                                    // 0x00
    Pair_140647EB0 tPair04;                     // 0x04
    int n0C;                                    // 0x0C
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_140647EB0 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_140647EB0 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_140647EB0 tRef;                         // 0x50
    int n58;                                    // 0x58

    Record_140647EB0(const Record_140647EB0& other);
};

// Copy constructor: copies every field and takes another reference on the shared object.
// 0x0000000140647EB0
Record_140647EB0::Record_140647EB0(const Record_140647EB0& other) = default;
