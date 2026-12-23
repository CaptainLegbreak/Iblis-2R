void sub_00000001409B4F70(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409B4F70
struct Object_140EDFD30;
void sub_0000000140EDFD30(Object_140EDFD30* pThis);   // 0x0000000140EDFD30
struct State_140EDBC20;
void sub_0000000140EDBC20(State_140EDBC20* pThis);   // 0x0000000140EDBC20

// 0x0000000140936260
void sub_0000000140936260(char* pThis, void* p2, void* p3, void* p4)
{
	sub_00000001409B4F70(pThis + 8, p2, p3, p4);
	sub_0000000140EDFD30((Object_140EDFD30*)(pThis + 0x348));
	sub_0000000140EDBC20((State_140EDBC20*)(pThis + 0x4B8));
}
