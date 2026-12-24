void sub_0000000140942320(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000140942320

// 0x00000001408C5C00
void sub_00000001408C5C00(char* pThis)
{
	reinterpret_cast<void (*)(char*)>(sub_0000000140942320)(pThis + 8);
	if (pThis[0x1E1] == 0)
	{
		*reinterpret_cast<long long*>(pThis + 0x368) = 0;
		*reinterpret_cast<int*>(pThis + 0x370) = 0;
		*reinterpret_cast<int*>(pThis + 0x378) = 0;
		pThis[0x390] = 0;
		*reinterpret_cast<int*>(pThis + 0x388) = 0;
		*reinterpret_cast<int*>(pThis + 0x3A0) = 0;
		*reinterpret_cast<int*>(pThis + 0x338) = 0;
		*reinterpret_cast<int*>(pThis + 0x350) = 0;
	}
}
