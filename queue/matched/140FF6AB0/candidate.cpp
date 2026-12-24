struct Reader_140FF6AB0 { void* vtbl; const float* pData; unsigned int nPos; };

// 0x0000000140FF6AB0
float sub_0000000140FF6AB0(Reader_140FF6AB0* pThis)
{
    return pThis->pData[pThis->nPos++];
}
