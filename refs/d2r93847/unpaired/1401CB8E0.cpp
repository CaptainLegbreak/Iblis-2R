float sub_000000014008B340(void* pObject);   // 0x000000014008B340
void sub_00000001401CBF30(void* pObject, float fValue);   // 0x00000001401CBF30

// 0x00000001401CB8E0
void sub_00000001401CB8E0(void* pObject)
{
    sub_00000001401CBF30(pObject, sub_000000014008B340(pObject));
}
