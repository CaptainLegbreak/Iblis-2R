// Writes "Failed to create security descriptor..." into the 256-byte buffer, then appends the text for the error
// code, keeping the buffer terminated. Returns the total length.
unsigned long long sub_0000000140B43A40(char* pBuffer, unsigned long long nSize, const char* pText);   // 0x0000000140B43A40
unsigned long long sub_0000000140BCA7D0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCA7D0

inline unsigned long long AppendError_140B68730(char* pBuffer, unsigned long long nSize, unsigned int nError)
{
    unsigned long long nLength = sub_0000000140BCA7D0(pBuffer, nSize, nError);
    if (nSize)
        pBuffer[nLength < nSize ? nLength : 0] = 0;
    return nLength;
}

// 0x0000000140B68730
unsigned long long sub_0000000140B68730(char* pBuffer, void* pUnused, unsigned int* pError)
{
    unsigned long long nSize = 0x100;
    unsigned long long nLength = sub_0000000140B43A40(pBuffer, nSize, "Failed to create security descriptor from string. Error:");
    if (nLength < nSize)
    {
        pBuffer += nLength;
        nSize -= nLength;
    }
    else
        nSize = 0;
    unsigned long long nAppended = AppendError_140B68730(pBuffer, nSize, *pError);
    if (nAppended < nSize)
        pBuffer[nAppended] = 0;
    return nLength + nAppended;
}
