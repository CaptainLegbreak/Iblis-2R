// Runs 0x140FC7C20 on the object, then 0x140FC80C0 (tail call).

void sub_0000000140FC7C20(void* pObject);   // 0x0000000140FC7C20
void sub_0000000140FC80C0(void* pObject);   // 0x0000000140FC80C0

// 0x0000000140FC7A20
void sub_0000000140FC7A20(void* pObject)
{
    sub_0000000140FC7C20(pObject);
    sub_0000000140FC80C0(pObject);
}
