struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x38];
};

// A singleton built on first use; its destructor clears it and then destroys the member at 0x20.
struct Object_0000000140755B80
{
    Object_0000000140755B80();   // 0x0000000140063E90
    ~Object_0000000140755B80() { Clear(); }
    void Clear();   // 0x0000000140064970

    char aHead[0x20];                       // 0x00
    Member_0000000140064AF0 tMember;        // 0x20
};

// 0x0000000140755B80
Object_0000000140755B80* sub_0000000140755B80()
{
    static Object_0000000140755B80 s_tObject;
    return &s_tObject;
}
