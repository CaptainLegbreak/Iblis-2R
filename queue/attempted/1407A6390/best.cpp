struct Writer_1407A6390
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual void Write(const char* pData, unsigned long long nSize);   // 0x48
};

// Writes nCount tab characters to the writer, at most 31 at a time.
// 0x00000001407A6390
void sub_00000001407A6390(unsigned int nCount, Writer_1407A6390* pWriter)
{
    while (nCount)
    {
        const unsigned int nMax = 31;
        unsigned int nChunk = nCount < nMax ? nCount : nMax;
        nCount -= nChunk;
        if (nChunk)
        {
            char aTabs[32];
            unsigned int i = nChunk;
            char* pEnd = aTabs + nChunk;
            do
                *--pEnd = '\t';
            while (--i);
            pWriter->Write(aTabs, nChunk);
        }
    }
}
