int sub_00000001401B7A20(void* pObject);   // 0x00000001401B7A20
int sub_0000000140273980(void* pObject, int nType);   // 0x0000000140273980
void* sub_00000001402826C0(void* pObject);   // 0x00000001402826C0
int sub_00000001402D7410(void* pObject);   // 0x00000001402D7410

// 0x00000001401B8F00
int sub_00000001401B8F00(void* pObject)
{
    if (sub_00000001402D7410(pObject))
    {
        if (!sub_00000001401B7A20(pObject))
            return 0;
        return 1;
    }

    void* pOwner = sub_00000001402826C0(pObject);
    if (pOwner && sub_0000000140273980(pOwner, 0x26))
        return 0;
    return 1;
}
