struct D2Object140FB6B70Strc
{
    char pad0x00[0x61];
    bool b61;                           // 0x61
};

struct Object_140FB6B90
{
    bool Update();   // 0x0000000140FB6B90
};

// 0x0000000140FB6B70
bool sub_0000000140FB6B70(D2Object140FB6B70Strc* pObject)
{
    if (!pObject->b61)
    {
        ((Object_140FB6B90*)pObject)->Update();
    }
    return true;
}
