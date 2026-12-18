// Runs 0x1402AD5B0 on the object, then the D2RCore-redirected call (original callee unknown) on it (tail call).

void sub_00000001402AD5B0(void* pObject);   // 0x00000001402AD5B0
void sub_00000001402AD5A6_Unknown(void* pObject);

// 0x00000001402AD590
void sub_00000001402AD590(void* pObject)
{
    sub_00000001402AD5B0(pObject);
    sub_00000001402AD5A6_Unknown(pObject);
}
