extern const char g_00000001417320E0[];   // 0x00000001417320E0
struct RecordVtbl_1404DF480;
extern const RecordVtbl_1404DF480 g_00000001417364A8;   // 0x00000001417364A8

struct String_1404D4C60
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x3D];                       // 0x18

    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
};

struct String_1404D4B70
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x7D];                       // 0x18

    String_1404D4B70(String_1404D4B70&& other);   // 0x00000001404D4B70
};

struct Element_1404DF860
{
    char a[0x10];
};

// An array of 0x10-byte elements with room for 8 inside; the capacity's top bit marks the inline storage.
struct Array_1404DF860
{
    Element_1404DF860* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10
    Element_1404DF860 aInline[8];               // 0x18

    void MoveFrom(Array_1404DF860* pOther);     // 0x00000001404DF9F0

    Array_1404DF860(Array_1404DF860&& tOther)
    {
        pData = aInline;
        nCapacity = (long long)0x8000000000000008ull;
        nCount = 0;
        MoveFrom(&tOther);
    }
};

struct Base_1404DF860
{
    const void* volatile pVtbl;                 // 0x00
    // iblis: differs volatile stands in for the compiler-written vptr stores, keeping them in their place
    int n08;                                    // 0x08
    unsigned long long n10;                     // 0x10
    unsigned long long n18;                     // 0x18
    unsigned long long n20;                     // 0x20
    int n28;                                    // 0x28

    Base_1404DF860(const Base_1404DF860& tOther)
    {
        pVtbl = g_00000001417320E0;
        n08 = tOther.n08;
        n10 = tOther.n10;
        n18 = tOther.n18;
        n20 = tOther.n20;
        n28 = tOther.n28;
    }
};

// non-original: an empty base that sets the derived vptr after the base and before the members, as the real class does.
struct SetVtbl_1404DF860
{
    explicit SetVtbl_1404DF860(Base_1404DF860* pBase) { pBase->pVtbl = &g_00000001417364A8; }
};

// The record's own data after the base part.
struct Data_1404DF860
{
    String_1404D4C60 tName;                     // 0x00
    String_1404D4B70 tText;                     // 0x58
    int nF0;                                    // 0xF0
    unsigned long long nF8;                     // 0xF8
    unsigned long long n100;                    // 0x100
    bool b108;                                  // 0x108
    bool b109;                                  // 0x109
    int n10C;                                   // 0x10C
    Array_1404DF860 tItems;                     // 0x110
};

struct Record_1404DF860 : Base_1404DF860, SetVtbl_1404DF860
{
    Data_1404DF860 tData;                       // 0x30

    Record_1404DF860(Record_1404DF860&& tOther);
};

// Move constructor: the base part copied, then the data moved (both strings and the item array move).
// 0x00000001404DF860
Record_1404DF860::Record_1404DF860(Record_1404DF860&& tOther)
    : Base_1404DF860(tOther), SetVtbl_1404DF860(this), tData(static_cast<Data_1404DF860&&>(tOther.tData))
{
}
