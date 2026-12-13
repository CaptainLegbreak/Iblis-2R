struct sub_0000000140BC18A0_Writer
{
    unsigned char aUnknown00[8];
    unsigned char* pBuffer;
    unsigned char* pCursor;
    unsigned long long nCapacity;
    unsigned long long nTotal;
};

// 0x0000000140BC18A0
void sub_0000000140BC18A0(sub_0000000140BC18A0_Writer* pWriter, const unsigned char* pData, unsigned long long nSize)
{
    pWriter->nTotal += nSize;
    if (pWriter->pBuffer != nullptr)
    {
        while (nSize != 0)
        {
            nSize--;
            if (static_cast<unsigned long long>(pWriter->pCursor - pWriter->pBuffer) >= pWriter->nCapacity)
            {
                return;
            }
            *pWriter->pCursor = *pData++;
            pWriter->pCursor++;
        }
    }
}
