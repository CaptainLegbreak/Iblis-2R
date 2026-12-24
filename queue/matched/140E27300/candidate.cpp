void sub_0000000140E27060(void* a, void* b, int c, int d);   // 0x0000000140E27060

// 0x0000000140E27300
int sub_0000000140E27300(void* p1, const unsigned char* pData)
{
    sub_0000000140E27060(p1, (void*)pData, 2, pData[1]);
    return 14;
}
