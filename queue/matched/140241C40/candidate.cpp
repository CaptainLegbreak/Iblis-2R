struct D2Object140241C40Strc
{
    int nMagic;                         // 0x00
    char pad0x04[0x48 - 0x04];
    int n48;                            // 0x48
};

// 0x0000000140241C40
int sub_0000000140241C40(D2Object140241C40Strc* pObject)
{
    if (pObject && pObject->nMagic == 0x1020304)
    {
        return pObject->n48;
    }

    return -1;
}
