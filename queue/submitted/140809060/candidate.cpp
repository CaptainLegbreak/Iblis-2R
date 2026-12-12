// Writes a bool setting as the text "true" or "false" through sub_00000001407E7FD0.
void sub_00000001407E7FD0(void* pWriter, int nKey, void* pName, const char* szValue);   // 0x00000001407E7FD0

// 0x0000000140809060
void sub_0000000140809060(void* pUnused, void* pWriter, int nKey, void* pName, const bool* pValue)
{
    sub_00000001407E7FD0(pWriter, nKey, pName, *pValue ? "true" : "false");
}
