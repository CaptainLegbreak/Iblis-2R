// Runs 0x1414D9E90 on the object, then 0x143E2B83E (tail call).

void sub_00000001414D9E90(void* pObject);   // 0x00000001414D9E90
void sub_0000000143E2B83E(void* pObject);   // 0x0000000143E2B83E

// 0x00000001414D9E70
void sub_00000001414D9E70(void* pObject)
{
    sub_00000001414D9E90(pObject);
    sub_0000000143E2B83E(pObject);
}
