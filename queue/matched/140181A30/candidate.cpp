int sub_0000000140180D60(void* pObject);   // 0x0000000140180D60
int IsA(void* pObject, int nType);   // 0x000000014022CD00
void* Weapon(void* pObject);   // 0x000000014023B720
struct Unit;
int sub_000000014028F730(Unit* unit);   // 0x000000014028F730

// 0x0000000140181A30
int sub_0000000140181A30(void* pObject)
{
    if (sub_000000014028F730((Unit*)pObject))
    {
        if (!sub_0000000140180D60(pObject))
            return 0;
        return 1;
    }

    void* pOwner = Weapon(pObject);
    if (pOwner && IsA(pOwner, 0x26))
        return 0;
    return 1;
}
