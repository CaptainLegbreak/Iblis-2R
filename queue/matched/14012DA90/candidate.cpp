struct State_14012DB00 { char _unk0x00[0x1]; bool bActive; };

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140099F10();   // 0x0000000140099F10
bool sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs this caller tests only al (test al,al), so the result is a bool here; the other unit declares int
void sub_0000000140092BA0(); // 0x0000000140092BA0
extern State_14012DB00* g_00000001418FC7B8; // 0x00000001418FC7B8

// 0x000000014012DA90
void sub_000000014012DA90()
{
    if (!sub_00000001407B2D20(((void*)sub_0000000140099F10())))
    {
        g_00000001418FC7B8->_unk0x00[0] = 0;
        sub_0000000140092BA0();
    }
}
