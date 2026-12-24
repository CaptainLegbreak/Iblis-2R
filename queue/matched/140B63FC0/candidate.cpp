struct D2Object140B63FC0Strc
{
    char pad0x00[0x5C];
    unsigned int n5C;                   // 0x5C
    int n60;                            // 0x60
};

// 0x0000000140B63FC0
bool sub_0000000140B63FC0(D2Object140B63FC0Strc* pObject)
{
    if (pObject->n5C < 0x100 && pObject->n60 > 0)
    {
        return false;
    }

    return true;
}
