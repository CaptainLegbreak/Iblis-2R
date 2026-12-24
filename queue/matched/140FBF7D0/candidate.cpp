int Tracked(void* pData);   // 0x0000000140FC04F0

// 0x0000000140FBF7D0
int sub_0000000140FBF7D0(void* pData)
{
    if (pData)
    {
        return Tracked(pData);
    }
    return 0;
}
