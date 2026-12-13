struct Reader140FC5930
{
    void* p0;
    const float* pCursor;
};

// 0x0000000140FC5930
float sub_0000000140FC5930(Reader140FC5930* pThis)
{
    return *pThis->pCursor++;
}
