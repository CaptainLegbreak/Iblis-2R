// Runs 0x140D2EC90 on the object, then 0x140D2E330 (tail call).

void sub_0000000140D2EC90(void* pObject);   // 0x0000000140D2EC90
void sub_0000000140D2E330(void* pObject);   // 0x0000000140D2E330

// 0x0000000140D2ED70
void sub_0000000140D2ED70(void* pObject)
{
    sub_0000000140D2EC90(pObject);
    sub_0000000140D2E330(pObject);
}
