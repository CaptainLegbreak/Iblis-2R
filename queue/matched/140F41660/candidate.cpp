struct Reader140F41660
{
    void* p0;
    const float* pCursor;
};

// 0x0000000140F41660
float sub_0000000140F41660(Reader140F41660* pThis)
{
    return *pThis->pCursor++;
}
