// Runs 0x1414D7B20 on the object, then 0x14086E630 (tail call).

void sub_00000001414D7B20(void* pObject);   // 0x00000001414D7B20
void sub_000000014086E630(void* pObject);   // 0x000000014086E630

// 0x00000001414D7B00
void sub_00000001414D7B00(void* pObject)
{
    sub_00000001414D7B20(pObject);
    sub_000000014086E630(pObject);
}
