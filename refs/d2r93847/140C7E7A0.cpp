// Runs 0x1414CF0D0 on the object, then 0x14086F830 (tail call).

void sub_00000001414CF0D0(void* pObject);   // 0x00000001414CF0D0
void sub_000000014086F830(void* pObject);   // 0x000000014086F830

// 0x00000001414CF080
void sub_00000001414CF080(void* pObject)
{
    sub_00000001414CF0D0(pObject);
    sub_000000014086F830(pObject);
}
