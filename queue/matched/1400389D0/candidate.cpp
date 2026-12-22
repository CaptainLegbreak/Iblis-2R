struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001401711D0();   // 0x00000001401711D0
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
extern int g_0000000141E28FE8;   // 0x0000000141E28FE8

// Stands for the compiler's dynamic initializer (??__E) of the global.
// 0x00000001400389D0
void sub_00000001400389D0()
{
    g_0000000141E28FE8 = sub_0000000140823E40(((void*)sub_00000001401711D0()));
}
