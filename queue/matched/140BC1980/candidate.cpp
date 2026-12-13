struct Buffer_0000000140BC1980 { void* pOwner; unsigned short* pBegin; unsigned short* pCurrent; unsigned long long nCapacity; };

// 0x0000000140BC1980
void sub_0000000140BC1980(Buffer_0000000140BC1980* pBuffer, unsigned short nChar, unsigned long long nCount)
{
    while (nCount != 0)
    {
        --nCount;
        if ((unsigned long long)(pBuffer->pCurrent - pBuffer->pBegin) >= pBuffer->nCapacity)
        {
            return;
        }
        *pBuffer->pCurrent = nChar;
        ++pBuffer->pCurrent;
    }
}
