struct Outer_14066EC20
{
    ~Outer_14066EC20();   // 0x000000014066EC20
};
struct sub_00000001401C8AB0_Obj;
void sub_00000001401C8AB0(sub_00000001401C8AB0_Obj* pThis);   // 0x00000001401C8AB0
void Member_140079D20(char* pThis);   // 0x0000000140085E30
// iblis: differs called here as a member destructor with only the object; other units pass extra register arguments
struct Array_14066F890;
void sub_000000014066F890(Array_14066F890* pArray);   // 0x000000014066F890
struct Object_0000000140666FD0;
struct Object_0000000140666FD0
{
    ~Object_0000000140666FD0();   // 0x0000000140666FD0
};

// Destructor: the eight 0x30-byte entries at 0x4F8 in reverse order, then the members at 0x2C8, 0x2A0 and 0x88, then the base.
// 0x000000014066EBB0
void sub_000000014066EBB0(char* pThis)
{
    char* pEntry = pThis + 0x678;
    for (unsigned long long nLeft = 8; nLeft; --nLeft)
    {
        pEntry -= 0x30;
        ((Outer_14066EC20*)pEntry)->~Outer_14066EC20();
    }
    sub_00000001401C8AB0((sub_00000001401C8AB0_Obj*)(pThis + 0x2C8));
    Member_140079D20(pThis + 0x2A0);
    sub_000000014066F890((Array_14066F890*)(pThis + 0x88));
    (reinterpret_cast<Object_0000000140666FD0*>(pThis))->~Object_0000000140666FD0();
}
