void sub_000000014105E030(float fFirst, float fSecond);   // 0x000000014105E030

// 0x000000014105E080
void sub_000000014105E080(char* pThis)
{
    sub_000000014105E030(*(float*)(pThis + 0x60), *(float*)(pThis + 0x64));
}
