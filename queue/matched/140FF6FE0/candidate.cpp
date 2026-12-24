struct Reader_140FF6FE0 { const float* pData; unsigned int nPos; };

// 0x0000000140FF6FE0
float sub_0000000140FF6FE0(Reader_140FF6FE0* pThis)
{
    return pThis->pData[pThis->nPos++];
}
