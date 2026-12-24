// A string with a 0x0F-character buffer of its own; the capacity's top bit marks that buffer.
struct SmallString_140C95E20
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x10];             // 0x18

    SmallString_140C95E20()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140C95E20
{
    int nEncoding;                  // 0x00
    char* pData;                    // 0x08
    unsigned long long nSize;       // 0x10
    unsigned long long nCapacity;   // 0x18
    char aBuffer[0x9B];             // 0x20

    String_140C95E20()
    {
        pData = aBuffer;
        nEncoding = 0;
        nSize = 0;
        *pData = 0;
        nCapacity = 0x800000000000009AULL;
    }
};

struct Vector_140C95E20
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};

struct Flags_140C95E20
{
    bool b0;
    bool b1;
    bool b2;
};

struct Scale_140C95E20
{
    float fValue;
    int nExtra;
};

struct Transform_140C95E20
{
    float f00;                          // 0x00
    float f04;                          // 0x04
    Scale_140C95E20 tScale08;           // 0x08
    Scale_140C95E20 tScale10;           // 0x10
    int n18;                            // 0x18
    short n1C;                          // 0x1C
    char n1E;                           // 0x1E
    long long n20 = 0;                  // 0x20
    long long n28 = 0;                  // 0x28
    long long n30 = 0;                  // 0x30
    long long n38 = 0;                  // 0x38
    long long n40 = 0;                  // 0x40

    Transform_140C95E20()
    {
        f00 = 1.0f;
        f04 = 1.0f;
        tScale08.fValue = 1.0f;
        tScale08.nExtra = 0;
        tScale10.fValue = 1.0f;
        tScale10.nExtra = 0;
        n18 = 0;
        n1C = 0;
        n1E = 0;
    }
};

struct Record_140C95E20
{
    short n00;                          // 0x00
    short n02 = 0;                      // 0x02
    int n04 = 0;                        // 0x04
    short n08 = 0;                      // 0x08
    long long n10 = 0;                  // 0x10
    long long n18 = 0;                  // 0x18
    long long n20 = 0;                  // 0x20
    long long n28 = 0;                  // 0x28
    int n30 = 0;                        // 0x30
    short n34 = 0;                      // 0x34
    Vector_140C95E20 tVector38{};       // 0x38
    SmallString_140C95E20 tName;        // 0x50
    String_140C95E20 tText;             // 0x78
    Transform_140C95E20 tTransform;     // 0x138
    long long n180 = 0;                 // 0x180
    long long n188 = 0;                 // 0x188
    char n190 = 0;                      // 0x190
    int n194 = 0;                       // 0x194
    Vector_140C95E20 tVector198{};      // 0x198
    long long n1B0 = 0;                 // 0x1B0
    long long n1B8 = 0;                 // 0x1B8
    long long n1C0 = 0;                 // 0x1C0
    long long n1C8 = 0;                 // 0x1C8
    long long n1D0 = 0;                 // 0x1D0
    int n1D8 = 0;                       // 0x1D8
    int n1DC;                           // 0x1DC
    Flags_140C95E20 tFlags{};           // 0x1E0

    Record_140C95E20();
};

// Sets up the record: everything cleared, both strings empty, scales at one, mode 2.
// 0x0000000140C95E20
Record_140C95E20::Record_140C95E20()
{
    n1DC = 2;
}
