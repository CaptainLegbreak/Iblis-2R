#include <new>

struct Shared_1406FC910
{
    char unk0x00[0x0C];
    long volatile nRefCount;                    // 0x0C
};

struct Ref_1406FC910
{
    Shared_1406FC910* pShared;

    Ref_1406FC910(Ref_1406FC910&& other) : pShared(other.pShared) { other.pShared = nullptr; }
};

struct Pair_1406FC910
{
    float fX;
    float fY;
};

struct Quad_1406FC910
{
    float aValues[4];
};

// A description record holding a counted reference.
struct Record_1406FC910
{
    int n00;                                    // 0x00
    Pair_1406FC910 tPair04;                     // 0x04
    int n0C;                                    // 0x0C
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_1406FC910 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_1406FC910 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_1406FC910 tRef;                         // 0x50
    int n58;                                    // 0x58

    Record_1406FC910(Record_1406FC910&& other) = default;
};

struct List_1406FC910
{
    Record_1406FC910* pFirst;               // 0x00
    Record_1406FC910* pLast;                // 0x08
    Record_1406FC910* pEnd;                 // 0x10

    Record_1406FC910* sub_00000001406FED90(Record_1406FC910* pWhere, Record_1406FC910&& tRecord);   // 0x00000001406FED90
    void Add(Record_1406FC910&& tRecord);
};

// Adds a record at the end, growing the list when it is full.
// 0x00000001406FC910
void List_1406FC910::Add(Record_1406FC910&& tRecord)
{
    if (pLast != pEnd)
    {
        new (pLast) Record_1406FC910(static_cast<Record_1406FC910&&>(tRecord));
        ++pLast;
        return;
    }
    sub_00000001406FED90(pLast, static_cast<Record_1406FC910&&>(tRecord));
}
