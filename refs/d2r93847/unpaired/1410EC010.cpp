// Runs 0x1410EC050 on the pointer kept at +0x20 with the second argument, and returns the second argument.

struct sub_00000001410EC010_Object
{
    char _unk0x00[0x20];
    void* pTarget;                                   // +0x20
};

void sub_00000001410EC050(void* pTarget, void* pValue);   // 0x00000001410EC050

// 0x00000001410EC010
void* sub_00000001410EC010(sub_00000001410EC010_Object* pObject, void* pValue)
{
    sub_00000001410EC050(pObject->pTarget, pValue);
    return pValue;
}
