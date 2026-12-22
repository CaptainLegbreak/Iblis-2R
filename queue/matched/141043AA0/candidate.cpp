int Tracked(void* pData);   // 0x00000001410447C0

// 0x0000000141043AA0
int sub_0000000141043AA0(void* pData)
{
    if (pData)
    {
        return Tracked(pData);
    }
    return 0;
}
