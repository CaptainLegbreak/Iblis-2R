struct sub_00000001415C3B00_First
{
    char _unk0x00[0x38];
};

struct sub_00000001415C3B00_Second
{
    char _unk0x00[0x8];
};

struct sub_00000001415C3B00_Derived : sub_00000001415C3B00_First, sub_00000001415C3B00_Second
{
    char _unk0x40[0x1A0];
    char tMember[0x8];                               // +0x1E0
};

void sub_00000001415E6720(void* pMember);   // 0x00000001415E6720

// Takes the second base (at +0x38) back to the derived object, then its member at +0x1E0.
// 0x00000001415C3B00
int sub_00000001415C3B00(sub_00000001415C3B00_Second* pBase)
{
    sub_00000001415E6720(static_cast<sub_00000001415C3B00_Derived*>(pBase)->tMember);
    return 0;
}
