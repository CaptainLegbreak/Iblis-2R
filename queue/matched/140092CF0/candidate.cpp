// Turns off each of the two enabled flags whose object (from 0x140099F10 and 0x14009A030) fails the check at
// 0x1407B2D20, and runs 0x140092BA0 when either flag changed.
struct State_14012DB00
{
    bool b00;                                   // 0x00
    bool bActive;                               // 0x01
};

extern State_14012DB00* g_00000001418FC7B8;   // 0x00000001418FC7B8
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140099F10();   // 0x0000000140099F10
Setting_0000000140093760* sub_000000014009A030();   // 0x000000014009A030
bool sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the definition tail-calls the second stage, so its result is that stage's; this caller tests only al
void sub_0000000140092BA0();   // 0x0000000140092BA0

// 0x0000000140092CF0
void sub_0000000140092CF0()
{
    bool bChanged = false;
    if (g_00000001418FC7B8->b00 && !sub_00000001407B2D20(((void*)sub_0000000140099F10())))
    {
        g_00000001418FC7B8->b00 = false;
        bChanged = true;
    }
    if (g_00000001418FC7B8->bActive && !sub_00000001407B2D20(((void*)sub_000000014009A030())))
    {
        g_00000001418FC7B8->bActive = false;
        bChanged = true;
    }
    if (bChanged)
        sub_0000000140092BA0();
}
