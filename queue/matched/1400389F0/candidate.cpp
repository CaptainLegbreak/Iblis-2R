void* sub_0000000140171030();   // 0x0000000140171030
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
extern int g_0000000141E28F1C;   // 0x0000000141E28F1C

// Stands for the compiler's dynamic initializer (??__E) of the global.
// 0x00000001400389F0
void sub_00000001400389F0()
{
	g_0000000141E28F1C = sub_0000000140823E40(sub_0000000140171030()) / 10;
}
