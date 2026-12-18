// Applies the value at +0x14 of the argument through 0x140AF97F0 when it differs from the object's +0x17C, then
// runs 0x140A7CA50 on the object. Written from the disassembly.

struct sub_0000000140AFB430_Arg
{
    char _unk0x00[0x14];
    int n14;                                         // +0x14
};

struct sub_0000000140AFB430_Object
{
    char _unk0x000[0x17C];
    int n17C;                                        // +0x17C
};

void sub_0000000140AF97F0(sub_0000000140AFB430_Object* pObject, const int& nValue);   // 0x0000000140AF97F0
bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140AFB430
bool sub_0000000140AFB430(sub_0000000140AFB430_Object* pObject, const sub_0000000140AFB430_Arg* pArg)
{
    {
        const int nValue = pArg->n14;
        if (pObject->n17C != nValue)
        {
            sub_0000000140AF97F0(pObject, nValue);
        }
    }

    return sub_0000000140A7CA50(pObject);
}
