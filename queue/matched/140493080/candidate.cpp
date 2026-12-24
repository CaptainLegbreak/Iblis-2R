extern const char g_0000000141645A60[];   // 0x0000000141645A60
struct RecordVtbl_140492CA0;
extern const RecordVtbl_140492CA0 g_00000001416499E8;   // 0x00000001416499E8

struct String_140488540
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x3D];                       // 0x18

    String_140488540(String_140488540&& other);   // 0x0000000140488540
};

struct String_140488450
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x7D];                       // 0x18

    String_140488450(String_140488450&& other);   // 0x0000000140488450
};

struct Element_140493080
{
    char a[0x10];
};

// An array of 0x10-byte elements with room for 8 inside; the capacity's top bit marks the inline storage.
struct Array_140493080
{
    Element_140493080* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10
    Element_140493080 aInline[8];               // 0x18

    void MoveFrom(Array_140493080* pOther);     // 0x0000000140493210

    Array_140493080(Array_140493080&& tOther)
    {
        pData = aInline;
        nCapacity = (long long)0x8000000000000008ull;
        nCount = 0;
        MoveFrom(&tOther);
    }
};

struct Base_140493080
{
    const void* volatile pVtbl;                 // 0x00
    // iblis: differs volatile stands in for the compiler-written vptr stores, keeping them in their place
    int n08;                                    // 0x08
    unsigned long long n10;                     // 0x10
    unsigned long long n18;                     // 0x18
    unsigned long long n20;                     // 0x20
    int n28;                                    // 0x28

    Base_140493080(const Base_140493080& tOther)
    {
        pVtbl = g_0000000141645A60;
        n08 = tOther.n08;
        n10 = tOther.n10;
        n18 = tOther.n18;
        n20 = tOther.n20;
        n28 = tOther.n28;
    }
};

// non-original: an empty base that sets the derived vptr after the base and before the members, as the real class does.
struct SetVtbl_140493080
{
    explicit SetVtbl_140493080(Base_140493080* pBase) { pBase->pVtbl = &g_00000001416499E8; }
};

// The record's own data after the base part.
struct Data_140493080
{
    String_140488540 tName;                     // 0x00
    String_140488450 tText;                     // 0x58
    int nF0;                                    // 0xF0
    unsigned long long nF8;                     // 0xF8
    unsigned long long n100;                    // 0x100
    bool b108;                                  // 0x108
    bool b109;                                  // 0x109
    int n10C;                                   // 0x10C
    Array_140493080 tItems;                     // 0x110
};

struct Record_140493080 : Base_140493080, SetVtbl_140493080
{
    Data_140493080 tData;                       // 0x30

    Record_140493080(Record_140493080&& tOther);
};

// Move constructor: the base part copied, then the data moved (both strings and the item array move).
// 0x0000000140493080
Record_140493080::Record_140493080(Record_140493080&& tOther)
    : Base_140493080(tOther), SetVtbl_140493080(this), tData(static_cast<Data_140493080&&>(tOther.tData))
{
}
