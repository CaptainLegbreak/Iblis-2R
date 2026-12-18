// Runs 0x14089B850 on the object, then 0x140888270 (tail call).

void sub_000000014089B850(void* pObject);   // 0x000000014089B850
void sub_0000000140888270(void* pObject);   // 0x0000000140888270

// 0x0000000140899FF0
void sub_0000000140899FF0(void* pObject)
{
    sub_000000014089B850(pObject);
    sub_0000000140888270(pObject);
}
