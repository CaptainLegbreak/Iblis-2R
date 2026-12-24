void sub_0000000140942320(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140942320
struct Object_140E5BA60;
void sub_0000000140E5BA60(Object_140E5BA60* pThis);   // 0x0000000140E5BA60
struct State_140E57950;
void sub_0000000140E57950(State_140E57950* pThis);   // 0x0000000140E57950

// 0x00000001408C5D20
void sub_00000001408C5D20(char* pThis, void* p2, void* p3, void* p4)
{
	sub_0000000140942320(pThis + 8, p2, p3, p4);
	sub_0000000140E5BA60((Object_140E5BA60*)(pThis + 0x4E8));
	sub_0000000140E57950((State_140E57950*)(pThis + 0x658));
}
