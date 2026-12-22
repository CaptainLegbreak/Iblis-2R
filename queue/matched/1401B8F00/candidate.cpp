int sub_00000001401B7A20(void* pObject);   // 0x00000001401B7A20
int IsA(void* pObject, int nType);   // 0x0000000140273980
void* Weapon(void* pObject);   // 0x00000001402826C0
struct Unit;
int sub_00000001402D7410(Unit* unit);   // 0x00000001402D7410

// 0x00000001401B8F00
int sub_00000001401B8F00(void* pObject)
{
    if (sub_00000001402D7410((Unit*)pObject))
    {
        if (!sub_00000001401B7A20(pObject))
            return 0;
        return 1;
    }

    void* pOwner = Weapon(pObject);
    if (pOwner && IsA(pOwner, 0x26))
        return 0;
    return 1;
}
