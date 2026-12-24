void sub_0000000140942320(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140942320

// 0x00000001408C91A0
void sub_00000001408C91A0(char* pThis, void* p2, void* p3, void* p4)
{
	sub_0000000140942320(pThis + 8, p2, p3, p4);
	if (*(bool*)(pThis + 0x209))
		return;
	*(long long*)(pThis + 0x390) = 0;
	*(int*)(pThis + 0x398) = 0;
	*(int*)(pThis + 0x3A0) = 0;
	*(bool*)(pThis + 0x3B8) = false;
	*(int*)(pThis + 0x3B0) = 0;
	*(int*)(pThis + 0x3C8) = 0;
	*(int*)(pThis + 0x360) = 0;
	*(int*)(pThis + 0x378) = 0;
}
