void sub_00000001409B4F70(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409B4F70

// 0x000000014093A110
void sub_000000014093A110(char* pThis, void* p2, void* p3, void* p4)
{
	sub_00000001409B4F70(pThis + 8, p2, p3, p4);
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
