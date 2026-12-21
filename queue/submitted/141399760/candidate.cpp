// Writes data to a stream as base64, padding the last group with '='.
struct Stream_1410E8510;
Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar);   // 0x00000001410E8510

// 0x0000000141399760
void sub_0000000141399760(Stream_1410E8510* pStream, const unsigned char* pData, unsigned long long nSize)
{
    const char* szTable = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    while (nSize >= 3)
    {
        unsigned long long nValue = ((unsigned long long)pData[0] << 8 | pData[1]) << 8 | pData[2];
        sub_00000001410E8510(pStream, szTable[nValue >> 18]);
        sub_00000001410E8510(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_00000001410E8510(pStream, szTable[(nValue >> 6) & 0x3F]);
        sub_00000001410E8510(pStream, szTable[nValue & 0x3F]);
        pData += 3;
        nSize -= 3;
    }
    switch (nSize)
    {
    case 1:
    {
        unsigned long long nValue = (unsigned long long)pData[0] << 16;
        sub_00000001410E8510(pStream, szTable[nValue >> 18]);
        sub_00000001410E8510(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_00000001410E8510(pStream, '=');
        sub_00000001410E8510(pStream, '=');
        break;
    }
    case 2:
    {
        unsigned long long nValue = ((unsigned long long)pData[0] << 8 | pData[1]) << 8;
        sub_00000001410E8510(pStream, szTable[nValue >> 18]);
        sub_00000001410E8510(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_00000001410E8510(pStream, szTable[(nValue >> 6) & 0x3F]);
        sub_00000001410E8510(pStream, '=');
        break;
    }
    }
}
