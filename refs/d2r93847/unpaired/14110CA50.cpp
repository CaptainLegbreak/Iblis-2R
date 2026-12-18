// 1 when 0x14110C940's value for the held range object (+0x08) falls outside [+0x10, +0x18), else 0. Written from
// the disassembly.

struct sub_000000014110CA50_Range
{
    char _unk0x00[0x10];
    unsigned short nFirst;                           // +0x10
    char _unk0x12[0x6];
    unsigned short nLast;                            // +0x18
};

struct sub_000000014110CA50_Object
{
    char _unk0x00[0x8];
    sub_000000014110CA50_Range* pRange;              // +0x08
};

unsigned short sub_000000014110C940(sub_000000014110CA50_Range* pRange);   // 0x000000014110C940

// 0x000000014110CA50
int sub_000000014110CA50(sub_000000014110CA50_Object* pObject)
{
    sub_000000014110CA50_Range* pRange = pObject->pRange;
    const unsigned short nValue = sub_000000014110C940(pRange);
    if (nValue >= pRange->nFirst && pRange->nLast > nValue)
        return 0;
    return 1;
}
