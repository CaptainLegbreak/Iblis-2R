// Applies the int the second argument points to (0x140901E60), then passes the global 0x1400B9B80 returns to
// 0x1400B9C20 (tail call).

void sub_0000000140901E60(int nValue);   // 0x0000000140901E60
int sub_00000001400B9B80();   // 0x00000001400B9B80
void sub_00000001400B9C20(int nValue);   // 0x00000001400B9C20

// 0x00000001400DCCD0
void sub_00000001400DCCD0(void* pContext, const int* pValue)
{
    sub_0000000140901E60(*pValue);
    sub_00000001400B9C20(sub_00000001400B9B80());
}
