// Writes data to a stream as base64, padding the last group with '='.
struct Stream_141064240;
Stream_141064240* sub_0000000141064240(Stream_141064240* pStream, char nChar);   // 0x0000000141064240

// 0x000000014130A900
void sub_000000014130A900(Stream_141064240* pStream, const unsigned char* pData, unsigned long long nSize)
{
    const char* szTable = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    while (nSize >= 3)
    {
        unsigned long long nValue = ((unsigned long long)pData[0] << 8 | pData[1]) << 8 | pData[2];
        sub_0000000141064240(pStream, szTable[nValue >> 18]);
        sub_0000000141064240(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_0000000141064240(pStream, szTable[(nValue >> 6) & 0x3F]);
        sub_0000000141064240(pStream, szTable[nValue & 0x3F]);
        pData += 3;
        nSize -= 3;
    }
    switch (nSize)
    {
    case 1:
    {
        unsigned long long nValue = (unsigned long long)pData[0] << 16;
        sub_0000000141064240(pStream, szTable[nValue >> 18]);
        sub_0000000141064240(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_0000000141064240(pStream, '=');
        sub_0000000141064240(pStream, '=');
        break;
    }
    case 2:
    {
        unsigned long long nValue = ((unsigned long long)pData[0] << 8 | pData[1]) << 8;
        sub_0000000141064240(pStream, szTable[nValue >> 18]);
        sub_0000000141064240(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_0000000141064240(pStream, szTable[(nValue >> 6) & 0x3F]);
        sub_0000000141064240(pStream, '=');
        break;
    }
    }
}
