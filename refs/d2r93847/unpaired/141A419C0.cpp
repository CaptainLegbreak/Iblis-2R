// Runs 0x1418055D0 on the second argument and returns it.

void sub_00000001418055D0(void* pObject);   // 0x00000001418055D0

// 0x0000000141A419C0
void* sub_0000000141A419C0(void* pUnused, void* pObject)
{
    sub_00000001418055D0(pObject);
    return pObject;
}
