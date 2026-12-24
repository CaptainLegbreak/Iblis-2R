void sub_0000000140942320(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140942320

// 0x00000001408C88A0
void sub_00000001408C88A0(char* pThis, void* p2, void* p3, void* p4)
{
	sub_0000000140942320(pThis + 8, p2, p3, p4);
	if (*(bool*)(pThis + 0x4A1))
		return;
	*(long long*)(pThis + 0x628) = 0;
	*(int*)(pThis + 0x630) = 0;
	*(int*)(pThis + 0x638) = 0;
	*(bool*)(pThis + 0x650) = false;
	*(int*)(pThis + 0x648) = 0;
	*(int*)(pThis + 0x660) = 0;
	*(int*)(pThis + 0x5F8) = 0;
	*(int*)(pThis + 0x610) = 0;
}
