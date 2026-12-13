struct D2Object140BDEBB0Strc
{
    char pad0x00[0x5C];
    unsigned int n5C;                   // 0x5C
    int n60;                            // 0x60
};

// 0x0000000140BDEBB0
bool sub_0000000140BDEBB0(D2Object140BDEBB0Strc* pObject)
{
    if (pObject->n5C < 0x100 && pObject->n60 > 0)
    {
        return false;
    }

    return true;
}
