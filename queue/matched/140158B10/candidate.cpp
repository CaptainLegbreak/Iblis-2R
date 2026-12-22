struct State_140158B10
{
	bool b00;
	bool bActive;   // +0x01
};

extern State_140158B10* g_00000001419EB828;   // 0x00000001419EB828

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AAC00();   // 0x00000001400AAC00
bool sub_0000000140823E40(void* pContext);   // 0x0000000140823E40
// iblis: differs the caller tests only al, so the result is a bool (the int prototype comes from a store into an int global)
void sub_00000001400A34A0();   // 0x00000001400A34A0

// 0x0000000140158B10
void sub_0000000140158B10()
{
	if (!sub_0000000140823E40(((void*)sub_00000001400AAC00())))
	{
		g_00000001419EB828->bActive = false;
		sub_00000001400A34A0();
	}
}
