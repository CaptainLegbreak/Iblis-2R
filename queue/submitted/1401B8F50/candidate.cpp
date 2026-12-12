int sub_00000001401B7A20(void* pObject);   // 0x00000001401B7A20
void* sub_00000001402826C0(void* pObject);   // 0x00000001402826C0

// 0x00000001401B8F50
int sub_00000001401B8F50(void* pObject)
{
    if (sub_00000001401B7A20(pObject) && sub_00000001402826C0(pObject))
    {
        return 1;
    }

    return 0;
}
