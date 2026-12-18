// Runs 0x1414C7720 on the object, then 0x143E2B83E (tail call).

void sub_00000001414C7720(void* pObject);   // 0x00000001414C7720
void sub_0000000143E2B83E(void* pObject);   // 0x0000000143E2B83E

// 0x00000001414C72A0
void sub_00000001414C72A0(void* pObject)
{
    sub_00000001414C7720(pObject);
    sub_0000000143E2B83E(pObject);
}
