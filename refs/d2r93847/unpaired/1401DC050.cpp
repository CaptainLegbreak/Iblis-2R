// Runs 0x1401DC2C0 on the object, then returns its float at +0x24.

struct sub_00000001401DC050_Object
{
    char _unk0x00[0x24];
    float fField24;                                  // +0x24
};

void sub_00000001401DC2C0(sub_00000001401DC050_Object* pObject);   // 0x00000001401DC2C0

// 0x00000001401DC050
float sub_00000001401DC050(sub_00000001401DC050_Object* pObject)
{
    sub_00000001401DC2C0(pObject);
    return pObject->fField24;
}
