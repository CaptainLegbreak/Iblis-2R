// Runs 0x1417B1E40 on the object, then 0x1417B1F60 (tail call).

void sub_00000001417B1E40(void* pObject);   // 0x00000001417B1E40
void sub_00000001417B1F60(void* pObject);   // 0x00000001417B1F60

// 0x00000001417B1E20
void sub_00000001417B1E20(void* pObject)
{
    sub_00000001417B1E40(pObject);
    sub_00000001417B1F60(pObject);
}
