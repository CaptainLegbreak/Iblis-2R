void sub_00000001409B4F70(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001409B4F70

// 0x00000001409399C0
void sub_00000001409399C0(char* pThis, void* p2, void* p3, void* p4)
{
	sub_00000001409B4F70(pThis + 8, p2, p3, p4);
	if (*(bool*)(pThis + 0x489))
		return;
	*(long long*)(pThis + 0x610) = 0;
	*(int*)(pThis + 0x618) = 0;
	*(int*)(pThis + 0x620) = 0;
	*(bool*)(pThis + 0x638) = false;
	*(int*)(pThis + 0x630) = 0;
	*(int*)(pThis + 0x648) = 0;
	*(int*)(pThis + 0x5E0) = 0;
	*(int*)(pThis + 0x5F8) = 0;
}
