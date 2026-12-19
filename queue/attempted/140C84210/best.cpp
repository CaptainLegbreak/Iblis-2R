struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};

// A singleton built on first use; its destructor clears it and then destroys the member at 0x20.
struct Object_0000000140C84210
{
    Object_0000000140C84210();   // 0x0000000140C857A0
    ~Object_0000000140C84210() { sub_0000000140069EC0(); }
    void sub_0000000140069EC0();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};

// 0x0000000140C84210
Object_0000000140C84210* sub_0000000140C84210()
{
    static Object_0000000140C84210 s_tObject;
    return &s_tObject;
}
