struct Member_000000014006A120
{
    ~Member_000000014006A120();   // 0x000000014006A120
    char aData[0x38];
};

// A singleton built on first use; its destructor clears it and then destroys the member at 0x20.
struct Object_00000001407C68F0
{
    Object_00000001407C68F0();   // 0x0000000140069180
    ~Object_00000001407C68F0() { sub_0000000140069EC0(); }
    void sub_0000000140069EC0();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_000000014006A120 tMember;        // 0x20
};

// 0x00000001407C68F0
Object_00000001407C68F0* sub_00000001407C68F0()
{
    static Object_00000001407C68F0 s_tObject;
    return &s_tObject;
}
