// Runs 0x140857C00 on the object, then 0x1408569A0 (tail call).

void sub_0000000140857C00(void* pObject);   // 0x0000000140857C00
void sub_00000001408569A0(void* pObject);   // 0x00000001408569A0

// 0x000000014155F890
void sub_000000014155F890(void* pObject)
{
    sub_0000000140857C00(pObject);
    sub_00000001408569A0(pObject);
}
