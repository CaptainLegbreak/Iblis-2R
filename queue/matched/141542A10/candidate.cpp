int sub_0000000141545A50(void* pObject);   // 0x0000000141545A50
struct Stream_1415409F0;
void sub_00000001415409F0(Stream_1415409F0* pStream);   // 0x00000001415409F0
void sub_0000000141545A80();   // 0x0000000141545A80

// 0x0000000141542A10
void sub_0000000141542A10(void* pObject)
{
    if (sub_0000000141545A50(pObject))
    {
        return;
    }

    if (pObject)
    {
        sub_00000001415409F0((Stream_1415409F0*)pObject);
    }

    sub_0000000141545A80();
}
