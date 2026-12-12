struct Reader_14107AD80 { void* vtbl; const float* pData; unsigned int nPos; };

// 0x000000014107AD80
float sub_000000014107AD80(Reader_14107AD80* pThis)
{
    return pThis->pData[pThis->nPos++];
}
