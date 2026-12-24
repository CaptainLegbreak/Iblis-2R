// Fills the settings message from the live game settings: three on/off settings and two numeric ones, each marking
// its field present.
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400989F0();   // 0x00000001400989F0
struct Setting_0000000140098CC0;
Setting_0000000140093760* sub_0000000140098CC0();   // 0x0000000140098CC0
struct Setting_0000000140098D50;
Setting_0000000140093760* sub_0000000140098D50();   // 0x0000000140098D50
struct Setting_0000000140098A80;
Setting_0000000140098A80* sub_0000000140098A80();   // 0x0000000140098A80
struct Setting_0000000140098BA0;
Setting_0000000140098BA0* sub_0000000140098BA0();   // 0x0000000140098BA0
int sub_00000001407B2D20(void* pSetting);   // 0x00000001407B2D20
// iblis: differs folded identical code: here it is the setting's value getter, which returns the int value

struct Message_140C1D4F0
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

// 0x0000000140C1D4F0
void sub_0000000140C1D4F0(Message_140C1D4F0* pMessage)
{
    pMessage->SetValue1C(sub_00000001407B2D20(sub_00000001400989F0()) != 0);
    pMessage->SetValue1D(sub_00000001407B2D20(((Setting_0000000140098CC0*)sub_0000000140098CC0())) != 0);
    pMessage->SetValue1E(sub_00000001407B2D20(((Setting_0000000140098D50*)sub_0000000140098D50())) != 0);
    pMessage->SetValue18(sub_00000001407B2D20(sub_0000000140098A80()));
    pMessage->SetValue20(sub_00000001407B2D20(sub_0000000140098BA0()));
}
