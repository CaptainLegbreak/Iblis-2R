// Fills the settings message from the live game settings: three on/off settings and two numeric ones, each marking
// its field present.
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A95C0();   // 0x00000001400A95C0
struct Setting_00000001400A9890;
Setting_00000001400A4060* sub_00000001400A9890();   // 0x00000001400A9890
struct Setting_00000001400A9920;
Setting_00000001400A4060* sub_00000001400A9920();   // 0x00000001400A9920
struct Setting_00000001400A9650;
Setting_00000001400A9650* sub_00000001400A9650();   // 0x00000001400A9650
struct Setting_00000001400A9770;
Setting_00000001400A9770* sub_00000001400A9770();   // 0x00000001400A9770
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
// iblis: differs folded identical code: here it is the setting's value getter, which returns the int value

struct Message_140C98FF0
{
    char pad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char pad14[0x18 - 0x14];
    int nValue18;                           // 0x18
    bool bValue1C;                          // 0x1C
    bool bValue1D;                          // 0x1D
    bool bValue1E;                          // 0x1E
    char pad1F;
    int nValue20;                           // 0x20

    void SetValue1C(bool b) { nHasBits |= 1; bValue1C = b; }
    void SetValue18(int n) { nHasBits |= 2; nValue18 = n; }
    void SetValue1D(bool b) { nHasBits |= 4; bValue1D = b; }
    void SetValue1E(bool b) { nHasBits |= 8; bValue1E = b; }
    void SetValue20(int n) { nHasBits |= 0x10; nValue20 = n; }
};

// 0x0000000140C98FF0
void sub_0000000140C98FF0(Message_140C98FF0* pMessage)
{
    pMessage->SetValue1C(sub_0000000140823E40(sub_00000001400A95C0()) != 0);
    pMessage->SetValue1D(sub_0000000140823E40(((Setting_00000001400A9890*)sub_00000001400A9890())) != 0);
    pMessage->SetValue1E(sub_0000000140823E40(((Setting_00000001400A9920*)sub_00000001400A9920())) != 0);
    pMessage->SetValue18(sub_0000000140823E40(sub_00000001400A9650()));
    pMessage->SetValue20(sub_0000000140823E40(sub_00000001400A9770()));
}
