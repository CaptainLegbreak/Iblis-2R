struct D2Object140FB6B70Strc
{
    char pad0x00[0x61];
    bool b61;                           // 0x61
};

void sub_0000000140FB6B90(D2Object140FB6B70Strc* pObject);   // 0x0000000140FB6B90

// 0x0000000140FB6B70
bool sub_0000000140FB6B70(D2Object140FB6B70Strc* pObject)
{
    if (!pObject->b61)
    {
        sub_0000000140FB6B90(pObject);
    }
    return true;
}
