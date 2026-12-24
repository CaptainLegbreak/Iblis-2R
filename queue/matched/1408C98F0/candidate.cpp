void sub_0000000140942320(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140942320

// 0x00000001408C98F0
void sub_00000001408C98F0(char* pThis, void* p2, void* p3, void* p4)
{
	sub_0000000140942320(pThis + 8, p2, p3, p4);
	if (*(bool*)(pThis + 0x381))
		return;
	*(long long*)(pThis + 0x508) = 0;
	*(int*)(pThis + 0x510) = 0;
	*(int*)(pThis + 0x518) = 0;
	*(bool*)(pThis + 0x530) = false;
	*(int*)(pThis + 0x528) = 0;
	*(int*)(pThis + 0x540) = 0;
	*(int*)(pThis + 0x4D8) = 0;
	*(int*)(pThis + 0x4F0) = 0;
}
