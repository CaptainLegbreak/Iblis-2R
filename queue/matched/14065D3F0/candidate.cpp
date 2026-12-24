struct Range_140613270
{
    void* pBegin;
    void* pEnd;
    Range_140613270(const Range_140613270& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};

void* sub_0000000140479150(Range_140613270 tRange);   // 0x0000000140479150
struct InlineString_14065D6B0;
InlineString_14065D6B0* sub_000000014065D6B0(InlineString_14065D6B0* pThis, unsigned long long nCount, char ch);   // 0x000000014065D6B0

struct Owner_14065D3F0
{
    char pad000[0x558];
    Range_140613270 tRange;                 // 0x558
    char pad568[0x12C8 - 0x568];
    unsigned char nFlag;                    // 0x12C8
};

// 0x000000014065D3F0
void* sub_000000014065D3F0(Owner_14065D3F0* pOwner, void* pOut)
{
    sub_000000014065D6B0((InlineString_14065D6B0*)pOut, (unsigned long long)(sub_0000000140479150(pOwner->tRange)), pOwner->nFlag);
    return pOut;
}
