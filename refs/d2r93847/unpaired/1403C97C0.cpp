// Runs 0x1403CB3C0 on the object twice (the second as a tail call).

void sub_00000001403CB3C0(void* pObject);   // 0x00000001403CB3C0

// 0x00000001403C97C0
void sub_00000001403C97C0(void* pObject)
{
    sub_00000001403CB3C0(pObject);
    sub_00000001403CB3C0(pObject);
}
