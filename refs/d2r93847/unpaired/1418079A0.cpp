// Runs 0x1401CF210 with the object and the second argument's pointer at +0x18, and returns the object.

struct sub_00000001418079A0_Source
{
    char _unk0x00[0x18];
    void* pField18;                                  // +0x18
};

void sub_00000001401CF210(void* pObject, void* pValue);   // 0x00000001401CF210

// 0x00000001418079A0
void* sub_00000001418079A0(void* pObject, sub_00000001418079A0_Source* pSource)
{
    sub_00000001401CF210(pObject, pSource->pField18);
    return pObject;
}
