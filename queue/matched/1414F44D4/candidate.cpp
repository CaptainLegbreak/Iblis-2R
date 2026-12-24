// Ported by tools/clone_port.py from the verified 0x0000000140CFD760 (sub_0000000140CFD760): the same code once relocations are masked.
void common_fseek(void* pObject, long long nValue);   // 0x00000001414F42C4

// Widens a signed 32-bit second argument and forwards both.

// 0x00000001414F44D4
void sub_00000001414F44D4(void* pObject, int nValue)
{
    common_fseek(pObject, nValue);
}
