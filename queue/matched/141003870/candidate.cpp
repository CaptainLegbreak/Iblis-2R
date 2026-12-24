bool sub_0000000141007290(void* pThis, void* a, void* b, int nKind); // 0x0000000141007290
struct Array_140F9FBE0;
void sub_0000000140F9FBE0(Array_140F9FBE0* pArray);   // 0x0000000140F9FBE0

// 0x0000000141003870
void sub_0000000141003870(void* pThis, void* a, void* b)
{
    if (!sub_0000000141007290(pThis, a, b, 0x1A))
        sub_0000000140F9FBE0((Array_140F9FBE0*)pThis);
}
