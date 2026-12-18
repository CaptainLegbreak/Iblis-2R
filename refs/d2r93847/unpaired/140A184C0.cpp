// Calls 0x140A184D0 with true as its second argument (tail call).

void sub_0000000140A184D0(void* pObject, bool bFlag);   // 0x0000000140A184D0

// 0x0000000140A184C0
void sub_0000000140A184C0(void* pObject)
{
    sub_0000000140A184D0(pObject, true);
}
