// ProcessAbilitiesBVT.cpp: fetches item 9 from the test object at 0x142A98F78 (virtual slot 25) into 0x142A98F30,
// asserts the player's count check 0x140385F10 finds nothing and that the item's flags (0x14036CBA0) have 0x10.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ItemCountPredicateStrc;
struct D2ItemCountContextStrc;

struct sub_0000000140261C30_Source;
struct sub_0000000140261C30_SourceVTable
{
    void* pReserved[25];
    D2UnitStrc* (*pfGetItem)(sub_0000000140261C30_Source* pSource, const unsigned long long& nIndex);   // +0xC8
};
struct sub_0000000140261C30_Source
{
    const sub_0000000140261C30_SourceVTable* pVTable;
};

int sub_0000000140385F10(D2UnitStrc*, unsigned char, D2ItemCountPredicateStrc*, D2ItemCountContextStrc*, int);   // 0x0000000140385F10
// iblis: differs this BVT passes the test player unit (0x142A98DB0, read with STATLIST_UnitGetStatValue elsewhere) as the first argument
unsigned int sub_000000014036CBA0(D2UnitStrc* pItem);   // 0x000000014036CBA0
extern sub_0000000140261C30_Source* g_0000000142A98F78;   // 0x0000000142A98F78
extern D2UnitStrc* g_0000000142A98F30;   // 0x0000000142A98F30
extern D2UnitStrc* g_0000000142A98DB0;   // 0x0000000142A98DB0

// 0x0000000140261C30
void sub_0000000140261C30(void* pTest)
{
    g_0000000142A98F30 = g_0000000142A98F78->pVTable->pfGetItem(g_0000000142A98F78, 9);
#line 385 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(!sub_0000000140385F10(g_0000000142A98DB0, 0, nullptr, nullptr, 0));
#line 386 "D2Client\\src\\Game\\BVT\\ProcessAbilitiesBVT.cpp"
    D2_ASSERT(sub_000000014036CBA0(g_0000000142A98F30) & 0x10);
}
