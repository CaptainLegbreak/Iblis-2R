// Ported by tools/clone_port.py from the verified 0x0000000140D81A30 (sub_0000000140D81A30): the same code once relocations are masked.
void common_fseek(void* pObject, long long nValue);   // 0x00000001415829E4

// Widens a signed 32-bit second argument and forwards both.

// 0x0000000141582BF4
void sub_0000000141582BF4(void* pObject, int nValue)
{
    common_fseek(pObject, nValue);
}
