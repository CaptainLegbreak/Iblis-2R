// Releases every non-null pointer of the range [ppBegin, ppEnd) through 0x140E6A0C0. Written from the disassembly.

void sub_0000000140E6A0C0(void* pObject);   // 0x0000000140E6A0C0

// 0x0000000140084780
void sub_0000000140084780(void** ppBegin, void** ppEnd)
{
    for (; ppBegin != ppEnd; ++ppBegin)
    {
        if (*ppBegin)
        {
            sub_0000000140E6A0C0(*ppBegin);
        }
    }
}
