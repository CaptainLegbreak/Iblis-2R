struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

// Writes a download result's name to the stream.
// 0x0000000141335C20
sub_0000000140326C60_Stream* sub_0000000141335C20(sub_0000000140326C60_Stream* pStream, int nResult)
{
    switch (nResult)
    {
    case 0:
        sub_0000000140326C60(pStream, "Success", 7);
        break;
    case 1:
        sub_0000000140326C60(pStream, "Pending", 7);
        break;
    case 2:
        sub_0000000140326C60(pStream, "Canceled", 8);
        break;
    case 3:
        sub_0000000140326C60(pStream, "Internal Error", 14);
        break;
    case 4:
        sub_0000000140326C60(pStream, "Bad url", 7);
        break;
    case 5:
        sub_0000000140326C60(pStream, "Failed to write file", 20);
        break;
    case 6:
        sub_0000000140326C60(pStream, "Connection Failed", 17);
        break;
    case 7:
        sub_0000000140326C60(pStream, "Timeout", 7);
        break;
    case 8:
        sub_0000000140326C60(pStream, "HTTP Failed", 11);
        break;
    case 9:
        sub_0000000140326C60(pStream, "404 File Not Found", 18);
        break;
    }
    return pStream;
}
