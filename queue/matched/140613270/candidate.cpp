struct Range_140613270
{
    void* pBegin;
    void* pEnd;

    Range_140613270(const Range_140613270& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};

void* sub_0000000140479150(Range_140613270 tRange);   // 0x0000000140479150

struct sub_00000001401B1240_Object;
void sub_0000000140604100(sub_00000001401B1240_Object* root);   // 0x0000000140604100

struct sub_00000001401B1240_Object
{
    char pad0[0x558];
    Range_140613270 tRange;  // 0x558
    char pad568[0x580 - 0x568];
    void* pResult;           // 0x580
};

// 0x0000000140613270
void sub_0000000140613270(sub_00000001401B1240_Object* pOwner)
{
    pOwner->pResult = sub_0000000140479150(pOwner->tRange);
    sub_0000000140604100(pOwner);
}
