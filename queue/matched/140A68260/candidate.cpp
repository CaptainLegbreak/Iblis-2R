bool sub_00000001413A5530(int c);   // 0x00000001413A5530

// Forwards its second argument to 0x1413A5530.
// 0x0000000140A68260
void sub_0000000140A68260(void* pUnused, int nValue)
{
    sub_00000001413A5530(nValue);
}
