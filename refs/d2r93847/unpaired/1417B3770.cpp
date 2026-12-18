// Runs 0x1417B3150 on the member at +0x28 with the second argument, and returns the second argument.

struct sub_00000001417B3770_Object
{
    char _unk0x00[0x28];
    char tMember;                                    // +0x28
};

void sub_00000001417B3150(void* pMember, void* pValue);   // 0x00000001417B3150

// 0x00000001417B3770
void* sub_00000001417B3770(sub_00000001417B3770_Object* pObject, void* pValue)
{
    sub_00000001417B3150(&pObject->tMember, pValue);
    return pValue;
}
