
#include <cstring>

struct sub_0000000140B04A90_Stream
{
    char aUnk00[0x20];
    char* pData;                            // 0x20
    char aUnk28[0x50];
    unsigned long long nEnd;                // 0x78
    char aUnk80[0x10];
    unsigned long long nPosition;           // 0x90
};

// 0x0000000140B04A90
unsigned long long sub_0000000140B04A90(void* pBuffer, void* pUnused, unsigned long long nSize, sub_0000000140B04A90_Stream* pStream)
{
    unsigned long long nPosition = pStream->nPosition;
    unsigned long long nAvailable = pStream->nEnd - nPosition;
    if (!nSize)
        return static_cast<unsigned long long>(-2);
    if (nAvailable <= nSize)
        nSize = nAvailable;
    if (nSize)
        memcpy(pBuffer, pStream->pData + nPosition, nSize);
    return nSize;
}
