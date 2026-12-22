struct State_140158B10 { char _unk0x00[0x1]; bool bActive; };

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AAAE0();   // 0x00000001400AAAE0
bool sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs this caller tests only al (test al,al), so the result is a bool here; the other unit declares int
void sub_00000001400A34A0(); // 0x00000001400A34A0
extern State_140158B10* g_00000001419EB828; // 0x00000001419EB828

// 0x0000000140158AA0
void sub_0000000140158AA0()
{
    if (!sub_0000000140823E40(((void*)sub_00000001400AAAE0())))
    {
        g_00000001419EB828->_unk0x00[0] = 0;
        sub_00000001400A34A0();
    }
}
