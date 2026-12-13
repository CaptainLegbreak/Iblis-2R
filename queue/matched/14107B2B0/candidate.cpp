struct Reader_14107B2B0 { const float* pData; unsigned int nPos; };

// 0x000000014107B2B0
float sub_000000014107B2B0(Reader_14107B2B0* pThis)
{
    return pThis->pData[pThis->nPos++];
}
