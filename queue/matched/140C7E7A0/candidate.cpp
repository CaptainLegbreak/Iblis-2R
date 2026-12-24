// Ported by tools/clone_port.py from the verified 0x0000000140C7E7C0 (sub_0000000140C7E7C0): the same code once relocations are masked.
void sub_0000000140C7E720(void* pObject);   // 0x0000000140C7E720
void sub_00000001405FD430(void* pObject);   // 0x00000001405FD430
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x0000000140C7E7A0
void sub_0000000140C7E7A0(void* pObject)
{
    sub_0000000140C7E720(pObject);
    sub_00000001405FD430(pObject);
}
