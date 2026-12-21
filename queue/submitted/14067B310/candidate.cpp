void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// A string with 16 bytes of inline storage; the top bit of the capacity marks a buffer it does not own.
struct String_14067B310
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    String_14067B310(const String_14067B310& o) { sub_000000014005CDA0(this, o.pData, o.nSize); }
};

struct Vec4_14067B310
{
    float x, y, z, w;
};

struct Block258_14067B310
{
    char aData[0x258];
};

struct Pair_14067B310
{
    int nFirst;
    int nSecond;
};

// Two strings followed by plain data.
struct Record_14067B310
{
    String_14067B310 tName;                 // 0x000
    String_14067B310 tPath;                 // 0x028
    Vec4_14067B310 t050;                    // 0x050
    Vec4_14067B310 t060;                    // 0x060
    Vec4_14067B310 t070;                    // 0x070
    Block258_14067B310 t080;                // 0x080
    bool b2D8;                              // 0x2D8
    bool b2D9;                              // 0x2D9
    Pair_14067B310 t2DC;                    // 0x2DC
};

// Copy-constructs a record in place.
// 0x000000014067B310
void sub_000000014067B310(Record_14067B310* pRecord, const Record_14067B310& tSource)
{
    pRecord->Record_14067B310::Record_14067B310(tSource);
}
