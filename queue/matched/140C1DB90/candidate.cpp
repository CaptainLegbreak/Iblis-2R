struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140097A10();   // 0x0000000140097A10
Setting_0000000140093760* sub_0000000140097BD0();   // 0x0000000140097BD0
Setting_0000000140093760* sub_0000000140097D90();   // 0x0000000140097D90
struct AutoMapCentersSetting_140097F30;
AutoMapCentersSetting_140097F30* sub_0000000140097F30();   // 0x0000000140097F30
struct AutoMapCentersSetting_140098060;
AutoMapCentersSetting_140098060* sub_0000000140098060();   // 0x0000000140098060
struct AutoMapCentersSetting_140098190;
AutoMapCentersSetting_140098190* sub_0000000140098190();   // 0x0000000140098190
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the verified body ends in a tail call to the second stage, whose int result is returned; this caller stores it

// A message whose setters mark a presence bit before storing the field.
struct Message_140C1DB90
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

// 0x0000000140C1DB90
void sub_0000000140C1DB90(Message_140C1DB90* pMessage)
{
    pMessage->set_n24(sub_00000001407B2D20(((void*)sub_0000000140097D90())));
    pMessage->set_b28(sub_00000001407B2D20(((void*)sub_0000000140097F30())) != 0);
    pMessage->set_b29(sub_00000001407B2D20(((void*)sub_0000000140098060())) != 0);
    pMessage->set_b2A(sub_00000001407B2D20(((void*)sub_0000000140098190())) != 0);
    pMessage->set_n18(sub_00000001407B2D20(((void*)sub_0000000140097A10())));
    pMessage->set_n20(sub_00000001407B2D20(((void*)sub_0000000140097BD0())));
}
