void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// A string with 16 bytes of inline storage; the top bit of the capacity marks a buffer it does not own.
struct String_14060B970
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    String_14060B970(const String_14060B970& o) { sub_000000014005CDB0(this, o.pData, o.nSize); }
};

struct Vec4_14060B970
{
    float x, y, z, w;
};

struct Block258_14060B970
{
    char aData[0x258];
};

struct Pair_14060B970
{
    int nFirst;
    int nSecond;
};

// Two strings followed by plain data.
struct Record_14060B970
{
    String_14060B970 tName;                 // 0x000
    String_14060B970 tPath;                 // 0x028
    Vec4_14060B970 t050;                    // 0x050
    Vec4_14060B970 t060;                    // 0x060
    Vec4_14060B970 t070;                    // 0x070
    Block258_14060B970 t080;                // 0x080
    bool b2D8;                              // 0x2D8
    bool b2D9;                              // 0x2D9
    Pair_14060B970 t2DC;                    // 0x2DC
};

// Copy-constructs a record in place.
// 0x000000014060B970
void sub_000000014060B970(Record_14060B970* pRecord, const Record_14060B970& tSource)
{
    pRecord->Record_14060B970::Record_14060B970(tSource);
}
