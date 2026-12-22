
// 0x14031B4C0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14031B4C0 { namespace {
struct Block_14031B4C0
{
    unsigned char aData[0x50];
};

struct Record_14031B4C0
{
    int n00;    // 0x00
    int n04;    // 0x04
    int n08;    // 0x08
    int n0C;    // 0x0C
    int n10;    // 0x10
    int n14;    // 0x14
    int n18;    // 0x18
    int n1C;    // 0x1C
    int n20;    // 0x20
    int n24;    // 0x24
    int n28;    // 0x28
    int n2C;    // 0x2C
    Block_14031B4C0 tBlock;         // 0x30
    bool bHasBlock;                 // 0x80
};

// Copies the twelve values, then the block only when the source has one.
// 0x000000014031B4C0
__declspec(noinline) Record_14031B4C0* sub_000000014031B4C0(Record_14031B4C0* pDest, const Record_14031B4C0* pSrc)
{
    pDest->n00 = pSrc->n00;
    pDest->n04 = pSrc->n04;
    pDest->n08 = pSrc->n08;
    pDest->n0C = pSrc->n0C;
    pDest->n10 = pSrc->n10;
    pDest->n14 = pSrc->n14;
    pDest->n18 = pSrc->n18;
    pDest->n1C = pSrc->n1C;
    pDest->n20 = pSrc->n20;
    pDest->n24 = pSrc->n24;
    pDest->n28 = pSrc->n28;
    pDest->n2C = pSrc->n2C;
    pDest->bHasBlock = pSrc->bHasBlock;
    if (pDest->bHasBlock)
        pDest->tBlock = pSrc->tBlock;
    return pDest;
}
} }
struct Block_14031B4C0
{
    unsigned char aData[0x50];
};

struct Record_14031B4C0
{
    int n00;    // 0x00
    int n04;    // 0x04
    int n08;    // 0x08
    int n0C;    // 0x0C
    int n10;    // 0x10
    int n14;    // 0x14
    int n18;    // 0x18
    int n1C;    // 0x1C
    int n20;    // 0x20
    int n24;    // 0x24
    int n28;    // 0x28
    int n2C;    // 0x2C
    Block_14031B4C0 tBlock;         // 0x30
    bool bHasBlock;                 // 0x80
};

__forceinline Record_14031B4C0* call_14031B4C0(Record_14031B4C0* a0, const Record_14031B4C0* a1) { return (Record_14031B4C0*)callee_14031B4C0::sub_000000014031B4C0((callee_14031B4C0::Record_14031B4C0*)a0, (const callee_14031B4C0::Record_14031B4C0*)a1); }

struct Vector_14031B110
{
    double x;
    double y;
    double z;
};

struct Table100_14031B110 { unsigned char aData[0x100]; };
struct Table800_14031B110 { unsigned char aData[0x800]; };
struct Table90_14031B110 { unsigned char aData[0x90]; };
struct Table680_14031B110 { unsigned int aData[0x1A0]; };
struct Table18E8_14031B110 { unsigned int aData[0x63A]; };
struct Table63A_14031B110 { unsigned short aData[0x31D]; };

struct Object_14031B110
{
    unsigned long long q00;             // 0x00
    unsigned long long q08;             // 0x08
    unsigned long long q10;             // 0x10
    unsigned long long q18;             // 0x18
    bool b20;                           // 0x20
    unsigned char aPad21[7];            // 0x21
    Record_14031B4C0 tRecord;           // 0x28
    Vector_14031B110 tVectorB0;         // 0xB0
    Vector_14031B110 tVectorC8;         // 0xC8
    Vector_14031B110 tVectorE0;         // 0xE0
    Table100_14031B110 tTableF8;        // 0xF8
    Table100_14031B110 tTable1F8;       // 0x1F8
    Table100_14031B110 tTable2F8;       // 0x2F8
    Table800_14031B110 tTable3F8;       // 0x3F8
    Table800_14031B110 tTableBF8;       // 0xBF8
    Table800_14031B110 tTable13F8;      // 0x13F8
    Block_14031B4C0 tBlock1BF8;         // 0x1BF8
    Table90_14031B110 tTable1C48;       // 0x1C48
    unsigned long long q1CD8;           // 0x1CD8
    unsigned short w1CE0;               // 0x1CE0
    Table680_14031B110 tTable1CE4;      // 0x1CE4
    Table18E8_14031B110 tTable2364;     // 0x2364
    unsigned long long q3C50;           // 0x3C50
    unsigned long long q3C58;           // 0x3C58
    Table63A_14031B110 tTable3C60;      // 0x3C60
    Table63A_14031B110 tTable429A;      // 0x429A
    unsigned long long q48D8;           // 0x48D8
    unsigned long long q48E0;           // 0x48E0
};

// Copies every member of the object; the record at 0x28 goes through its own copy.
// 0x000000014031B110
Object_14031B110* sub_000000014031B110(Object_14031B110* pDest, const Object_14031B110* pSrc)
{
    pDest->q00 = pSrc->q00;
    pDest->q08 = pSrc->q08;
    pDest->q10 = pSrc->q10;
    pDest->q18 = pSrc->q18;
    pDest->b20 = pSrc->b20;
    call_14031B4C0(&pDest->tRecord, &pSrc->tRecord);
    pDest->tVectorB0 = pSrc->tVectorB0;
    pDest->tVectorC8 = pSrc->tVectorC8;
    pDest->tVectorE0 = pSrc->tVectorE0;
    pDest->tTableF8 = pSrc->tTableF8;
    pDest->tTable1F8 = pSrc->tTable1F8;
    pDest->tTable2F8 = pSrc->tTable2F8;
    pDest->tTable3F8 = pSrc->tTable3F8;
    pDest->tTableBF8 = pSrc->tTableBF8;
    pDest->tTable13F8 = pSrc->tTable13F8;
    pDest->tBlock1BF8 = pSrc->tBlock1BF8;
    pDest->tTable1C48 = pSrc->tTable1C48;
    pDest->q1CD8 = pSrc->q1CD8;
    pDest->w1CE0 = pSrc->w1CE0;
    pDest->tTable1CE4 = pSrc->tTable1CE4;
    pDest->tTable2364 = pSrc->tTable2364;
    pDest->q3C50 = pSrc->q3C50;
    pDest->q3C58 = pSrc->q3C58;
    pDest->tTable3C60 = pSrc->tTable3C60;
    pDest->tTable429A = pSrc->tTable429A;
    pDest->q48D8 = pSrc->q48D8;
    pDest->q48E0 = pSrc->q48E0;
    return pDest;
}
