// Turns off each of the two enabled flags whose object (from 0x1400AAAE0 and 0x1400AAC00) fails the check at
// 0x140823E40, and runs 0x1400A34A0 when either flag changed.
struct State_140158B10
{
    bool b00;                                   // 0x00
    bool bActive;                               // 0x01
};

extern State_140158B10* g_00000001419EB828;   // 0x00000001419EB828
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AAAE0();   // 0x00000001400AAAE0
Setting_00000001400A4060* sub_00000001400AAC00();   // 0x00000001400AAC00
bool sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the definition tail-calls the second stage, so its result is that stage's; this caller tests only al
void sub_00000001400A34A0();   // 0x00000001400A34A0

// 0x00000001400A35F0
void sub_00000001400A35F0()
{
    bool bChanged = false;
    if (g_00000001419EB828->b00 && !sub_0000000140823E40(((void*)sub_00000001400AAAE0())))
    {
        g_00000001419EB828->b00 = false;
        bChanged = true;
    }
    if (g_00000001419EB828->bActive && !sub_0000000140823E40(((void*)sub_00000001400AAC00())))
    {
        g_00000001419EB828->bActive = false;
        bChanged = true;
    }
    if (bChanged)
        sub_00000001400A34A0();
}
