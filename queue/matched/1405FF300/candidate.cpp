struct Outer_1405FF370
{
    ~Outer_1405FF370();   // 0x00000001405FF370
};
struct sub_0000000140186690_Obj;
void sub_0000000140186690(sub_0000000140186690_Obj* pThis);   // 0x0000000140186690
void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs called here as a member destructor with only the object; other units pass extra register arguments
struct Array_1405FFFE0;
void sub_00000001405FFFE0(Array_1405FFFE0* pArray);   // 0x00000001405FFFE0
struct Object_00000001405F7690;
struct Object_00000001405F7690
{
    ~Object_00000001405F7690();   // 0x00000001405F7690
};

// Destructor: the eight 0x30-byte entries at 0x4F8 in reverse order, then the members at 0x2C8, 0x2A0 and 0x88, then the base.
// 0x00000001405FF300
void sub_00000001405FF300(char* pThis)
{
    char* pEntry = pThis + 0x678;
    for (unsigned long long nLeft = 8; nLeft; --nLeft)
    {
        pEntry -= 0x30;
        ((Outer_1405FF370*)pEntry)->~Outer_1405FF370();
    }
    sub_0000000140186690((sub_0000000140186690_Obj*)(pThis + 0x2C8));
    Member_14006EFD0(pThis + 0x2A0);
    sub_00000001405FFFE0((Array_1405FFFE0*)(pThis + 0x88));
    (reinterpret_cast<Object_00000001405F7690*>(pThis))->~Object_00000001405F7690();
}
