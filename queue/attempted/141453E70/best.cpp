struct Object_141453E70
{
    char aData[0x10];
    Object_141453E70(); // 0x0000000141453ED0
    ~Object_141453E70();
};

// 0x0000000141453E70
Object_141453E70* sub_0000000141453E70()
{
    static Object_141453E70 s_tObject;
    return &s_tObject;
}
