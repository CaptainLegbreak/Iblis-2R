struct Object_1413C5830
{
    char aData[0x10];
    Object_1413C5830(); // 0x00000001413C5890
    ~Object_1413C5830();
};

// 0x00000001413C5830
Object_1413C5830* sub_00000001413C5830()
{
    static Object_1413C5830 s_tObject;
    return &s_tObject;
}
