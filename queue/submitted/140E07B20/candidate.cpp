typedef unsigned long long size_t;
typedef int (*ReadFn_140E07730)(void* pDest, size_t* pSize, void* pUser);

// A big-endian bit reader's word buffer.
struct BitReader_140E07730
{
    unsigned int* pWords;                   // 0x00
    unsigned int nCapacity;                 // 0x08, in words
    unsigned int nWords;                    // 0x0C, whole words held
    unsigned int nTailBytes;                // 0x10, bytes of a partial word after them
    unsigned int nConsumed;                 // 0x14, words already read
    unsigned int nBitsInWord;               // 0x18, bits still to read in the current word
    char unk1C[0x28 - 0x1C];
    ReadFn_140E07730 pfnRead;               // 0x28
    void* pUser;                            // 0x30
};

int sub_0000000140E07730(BitReader_140E07730* pReader);   // 0x0000000140E07730
int sub_0000000140E07850(BitReader_140E07730* pReader, unsigned int* pValue, unsigned int nBits);   // 0x0000000140E07850

// Skips bytes: byte by byte until word-aligned, then whole words at a time (refilling as needed) and the rest byte by
// byte; 0 when the input runs out.
// 0x0000000140E07B20
int sub_0000000140E07B20(BitReader_140E07730* pReader, unsigned int nBytes)
{
    unsigned int nValue;
    while (nBytes)
    {
        if (!pReader->nBitsInWord)
        {
            if (nBytes >= 4)
            {
                do
                {
                    if (pReader->nConsumed < pReader->nWords)
                    {
                        pReader->nConsumed++;
                        nBytes -= 4;
                    }
                    else if (!sub_0000000140E07730(pReader))
                    {
                        return 0;
                    }
                } while (nBytes >= 4);
                if (!nBytes)
                    return 1;
            }
            do
            {
                if (!sub_0000000140E07850(pReader, &nValue, 8))
                    return 0;
            } while (--nBytes);
            return 1;
        }
        if (!sub_0000000140E07850(pReader, &nValue, 8))
            return 0;
        --nBytes;
    }
    return 1;
}
