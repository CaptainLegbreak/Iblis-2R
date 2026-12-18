// 0x0000000141485880  when 0x140077E10 is set and the count at +0x8B8 is zero, runs 0x141487260 first; then 0x1408CD970
// D2R-only (unidentified widget/panel class).

struct sub_0000000141485880_Object
{
    char _unk0x000[0x8B8];
    int nCount8B8;                                     // +0x8B8
};

bool sub_0000000140077E10();   // 0x0000000140077E10
void sub_0000000141487260(sub_0000000141485880_Object* pObject);   // 0x0000000141487260
void sub_00000001408CD970(void* pObject);   // 0x00000001408CD970

// 0x0000000141485880
void sub_0000000141485880(sub_0000000141485880_Object* pObject)
{
    if (sub_0000000140077E10() && pObject->nCount8B8 == 0)
    {
        sub_0000000141487260(pObject);
    }
    sub_00000001408CD970(pObject);
}
