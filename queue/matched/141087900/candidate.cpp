bool sub_000000014108B560(void* pThis, void* a, void* b, int nKind); // 0x000000014108B560
struct Array_141023EB0;
void sub_0000000141023EB0(Array_141023EB0* pArray);   // 0x0000000141023EB0

// 0x0000000141087900
void sub_0000000141087900(void* pThis, void* a, void* b)
{
    if (!sub_000000014108B560(pThis, a, b, 2))
        sub_0000000141023EB0((Array_141023EB0*)pThis);
}
