// Reads a block through the reader's read callback and checks that all of it came; when asked, swaps the byte order
// of every 32-bit word in it.
struct Reader_0000000140E1DB30;
typedef int (*ReadFunc_0000000140E1DB30)(Reader_0000000140E1DB30* pReader, int nWhat, int nSize, void* pBuffer);

struct Reader_0000000140E1DB30
{
    void* p00;
    ReadFunc_0000000140E1DB30 pfRead;       // +0x08
};

// 0x0000000140E1DB30
bool sub_0000000140E1DB30(int nWhat, Reader_0000000140E1DB30* pReader, bool bSwap, int nSize, void* pBuffer)
{
    if (pReader->pfRead(pReader, nWhat, nSize, pBuffer) == nSize)
    {
        if (bSwap)
        {
            unsigned int* pWord = (unsigned int*)pBuffer;
            for (unsigned long long n = ((unsigned long long)(long long)nSize + 3) >> 2; n; --n, ++pWord)
            {
                unsigned int x = *pWord;
                *pWord = (x >> 24) | ((x >> 8) & 0xFF00) | ((x << 8) & 0xFF0000) | (x << 24);
            }
        }
        return true;
    }
    return false;
}
