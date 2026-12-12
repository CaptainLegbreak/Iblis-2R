struct D2Object140288B70Strc
{
    int nMagic;                         // 0x00
    char pad0x04[0x48 - 0x04];
    int n48;                            // 0x48
};

// 0x0000000140288B70
int sub_0000000140288B70(D2Object140288B70Strc* pObject)
{
    if (pObject && pObject->nMagic == 0x1020304)
    {
        return pObject->n48;
    }

    return -1;
}
