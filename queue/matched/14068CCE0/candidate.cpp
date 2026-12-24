#include <new>

struct Shared_14068CCE0
{
    char unk0x00[0x0C];
    long volatile nRefCount;                    // 0x0C
};

struct Ref_14068CCE0
{
    Shared_14068CCE0* pShared;

    Ref_14068CCE0(Ref_14068CCE0&& other) : pShared(other.pShared) { other.pShared = nullptr; }
};

struct Pair_14068CCE0
{
    float fX;
    float fY;
};

struct Quad_14068CCE0
{
    float aValues[4];
};

// A description record holding a counted reference.
struct Record_14068CCE0
{
    int n00;                                    // 0x00
    Pair_14068CCE0 tPair04;                     // 0x04
    int n0C;                                    // 0x0C
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    unsigned char n20;                          // 0x20
    unsigned char n21;                          // 0x21
    unsigned char n22;                          // 0x22
    unsigned char n23;                          // 0x23
    Quad_14068CCE0 tQuad24;                     // 0x24
    int n34;                                    // 0x34
    Pair_14068CCE0 tPair38;                     // 0x38
    int n40;                                    // 0x40
    void* p48;                                  // 0x48
    Ref_14068CCE0 tRef;                         // 0x50
    int n58;                                    // 0x58

    Record_14068CCE0(Record_14068CCE0&& other) = default;
};

struct List_14068CCE0
{
    Record_14068CCE0* pFirst;               // 0x00
    Record_14068CCE0* pLast;                // 0x08
    Record_14068CCE0* pEnd;                 // 0x10

    Record_14068CCE0* sub_000000014068F160(Record_14068CCE0* pWhere, Record_14068CCE0&& tRecord);   // 0x000000014068F160
    void Add(Record_14068CCE0&& tRecord);
};

// Adds a record at the end, growing the list when it is full.
// 0x000000014068CCE0
void List_14068CCE0::Add(Record_14068CCE0&& tRecord)
{
    if (pLast != pEnd)
    {
        new (pLast) Record_14068CCE0(static_cast<Record_14068CCE0&&>(tRecord));
        ++pLast;
        return;
    }
    sub_000000014068F160(pLast, static_cast<Record_14068CCE0&&>(tRecord));
}
