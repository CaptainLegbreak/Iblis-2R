int sub_0000000140180D60(void* pObject);   // 0x0000000140180D60
void* Weapon(void* pObject);   // 0x000000014023B720

// 0x0000000140181A80
int sub_0000000140181A80(void* pObject)
{
    if (sub_0000000140180D60(pObject) && Weapon(pObject))
    {
        return 1;
    }

    return 0;
}
