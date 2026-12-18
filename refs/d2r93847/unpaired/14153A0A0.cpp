// Runs 0x140849A70 on the object, then 0x1408569A0 (tail call).

void sub_0000000140849A70(void* pObject);   // 0x0000000140849A70
void sub_00000001408569A0(void* pObject);   // 0x00000001408569A0

// 0x000000014153A0A0
void sub_000000014153A0A0(void* pObject)
{
    sub_0000000140849A70(pObject);
    sub_00000001408569A0(pObject);
}
