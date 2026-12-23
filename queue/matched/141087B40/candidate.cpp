bool sub_000000014108B560(void* pThis, void* a, void* b, int nKind); // 0x000000014108B560
struct Array_141023EB0;
void sub_0000000141023EB0(Array_141023EB0* pArray);   // 0x0000000141023EB0

// 0x0000000141087B40
void sub_0000000141087B40(void* pThis, void* a, void* b)
{
    if (!sub_000000014108B560(pThis, a, b, 0x1A))
        sub_0000000141023EB0((Array_141023EB0*)pThis);
}
