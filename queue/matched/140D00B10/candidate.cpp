// Ported by tools/clone_port.py from the verified 0x0000000140D00B30 (sub_0000000140D00B30): the same code once relocations are masked.
void sub_0000000140D00A90(void* pObject);   // 0x0000000140D00A90
void sub_000000014066CD70(void* pObject);   // 0x000000014066CD70
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x0000000140D00B10
void sub_0000000140D00B10(void* pObject)
{
    sub_0000000140D00A90(pObject);
    sub_000000014066CD70(pObject);
}
