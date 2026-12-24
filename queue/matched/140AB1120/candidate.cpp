
#include <cstring>

struct Vector_140AB1120
{
    unsigned int nSize;                     // 0x00
    unsigned int* pData;                    // 0x08

    void Grow(unsigned int nCount);   // 0x0000000140AB1B60

    void Resize(unsigned long long nNewSize)
    {
        if (nNewSize > nSize)
            Grow(static_cast<unsigned int>(nNewSize - nSize));
        nSize = static_cast<unsigned int>(nNewSize);
    }

    void Reserve(unsigned long long nIndex)
    {
        if (nIndex >= nSize)
        {
            Grow(static_cast<unsigned int>(nIndex - nSize + 1));
            memset(&pData[nSize], 0, (nIndex - nSize + 1) * sizeof(unsigned int));
            nSize = static_cast<unsigned int>(nIndex + 1);
        }
    }

};

struct Flags_140AB1120
{
    Vector_140AB1120 tFlags;                // 0x00
    void* p10;                              // 0x10
    unsigned int nCurrent;                  // 0x18

    void MarkCurrent();
};

// Grows the flags to cover the current index and sets its flag.
// 0x0000000140AB1120
void Flags_140AB1120::MarkCurrent()
{
    tFlags.Resize(nCurrent + 1);
    tFlags.Reserve(nCurrent);
    tFlags.pData[nCurrent] = 1;
}
