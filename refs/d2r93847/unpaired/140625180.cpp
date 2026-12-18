// Runs 0x14061F400 on the object, then the D2RCore-redirected call (original callee unknown) on it (tail call).

void sub_000000014061F400(void* pObject);   // 0x000000014061F400
void sub_0000000140625196_Unknown(void* pObject);

// 0x0000000140625180
void sub_0000000140625180(void* pObject)
{
    sub_000000014061F400(pObject);
    sub_0000000140625196_Unknown(pObject);
}
