struct sub_00000001401DBF50_Object
{
    char _unk0x00[0x10];
    long long nCurrent;                              // +0x10
    long long nLimit;                                // +0x18
};

void sub_00000001401DC2C0(sub_00000001401DBF50_Object* pObject);   // 0x00000001401DC2C0

// 0x00000001401DBF50
bool sub_00000001401DBF50(sub_00000001401DBF50_Object* pObject)
{
    sub_00000001401DC2C0(pObject);
    return pObject->nCurrent < pObject->nLimit;
}
