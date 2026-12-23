struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A85E0();   // 0x00000001400A85E0
Setting_00000001400A4060* sub_00000001400A87A0();   // 0x00000001400A87A0
Setting_00000001400A4060* sub_00000001400A8960();   // 0x00000001400A8960
struct AutoMapCentersSetting_1400A8B00;
AutoMapCentersSetting_1400A8B00* sub_00000001400A8B00();   // 0x00000001400A8B00
struct AutoMapCentersSetting_1400A8C30;
AutoMapCentersSetting_1400A8C30* sub_00000001400A8C30();   // 0x00000001400A8C30
struct AutoMapCentersSetting_1400A8D60;
AutoMapCentersSetting_1400A8D60* sub_00000001400A8D60();   // 0x00000001400A8D60
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the verified body ends in a tail call to the second stage, whose int result is returned; this caller stores it

// A message whose setters mark a presence bit before storing the field.
struct Message_140C99690
{
    char _unk0x0[0x10];
    unsigned int nHasBits;                           // 0x10
    char _unk0x14[0x4];
    int n18;                                         // 0x18
    int n1C;                                         // 0x1C
    int n20;                                         // 0x20
    int n24;                                         // 0x24
    bool b28;                                        // 0x28
    bool b29;                                        // 0x29
    bool b2A;                                        // 0x2A

    void set_n18(int nValue) { nHasBits |= 0x1; n18 = nValue; }
    void set_n20(int nValue) { nHasBits |= 0x4; n20 = nValue; }
    void set_n24(int nValue) { nHasBits |= 0x8; n24 = nValue; }
    void set_b28(bool bValue) { nHasBits |= 0x10; b28 = bValue; }
    void set_b29(bool bValue) { nHasBits |= 0x20; b29 = bValue; }
    void set_b2A(bool bValue) { nHasBits |= 0x40; b2A = bValue; }
};

// 0x0000000140C99690
void sub_0000000140C99690(Message_140C99690* pMessage)
{
    pMessage->set_n24(sub_0000000140823E40(((void*)sub_00000001400A8960())));
    pMessage->set_b28(sub_0000000140823E40(((void*)sub_00000001400A8B00())) != 0);
    pMessage->set_b29(sub_0000000140823E40(((void*)sub_00000001400A8C30())) != 0);
    pMessage->set_b2A(sub_0000000140823E40(((void*)sub_00000001400A8D60())) != 0);
    pMessage->set_n18(sub_0000000140823E40(((void*)sub_00000001400A85E0())));
    pMessage->set_n20(sub_0000000140823E40(((void*)sub_00000001400A87A0())));
}
