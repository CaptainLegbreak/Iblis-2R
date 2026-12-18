// Passes its second argument to 0x1412ACDD4, which does not return.

[[noreturn]] void sub_00000001412ACDD4(int nValue);   // 0x00000001412ACDD4

// 0x0000000140A04EB0
void sub_0000000140A04EB0(void* pObject, int nValue)
{
    sub_00000001412ACDD4(nValue);
}
