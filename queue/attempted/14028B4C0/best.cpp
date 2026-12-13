struct Object_14028B4C0
{
    char aData[0x10];
    Object_14028B4C0(); // 0x000000014028B520
    ~Object_14028B4C0();
};

// 0x000000014028B4C0
Object_14028B4C0* sub_000000014028B4C0()
{
    static Object_14028B4C0 s_tObject;
    return &s_tObject;
}
