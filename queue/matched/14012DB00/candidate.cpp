struct State_14012DB00
{
	bool b00;
	bool bActive;   // +0x01
};

extern State_14012DB00* g_00000001418FC7B8;   // 0x00000001418FC7B8

struct Setting_0000000140093760;
Setting_0000000140093760* sub_000000014009A030();   // 0x000000014009A030
bool sub_00000001407B2D20(void* pContext);   // 0x00000001407B2D20
// iblis: differs the caller tests only al, so the result is a bool (the int prototype comes from a store into an int global)
void sub_0000000140092BA0();   // 0x0000000140092BA0

// 0x000000014012DB00
void sub_000000014012DB00()
{
	if (!sub_00000001407B2D20(((void*)sub_000000014009A030())))
	{
		g_00000001418FC7B8->bActive = false;
		sub_0000000140092BA0();
	}
}
