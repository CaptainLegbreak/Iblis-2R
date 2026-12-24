struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

// Writes a download result's name to the stream.
// 0x00000001412AF170
sub_00000001402DD770_Stream* sub_00000001412AF170(sub_00000001402DD770_Stream* pStream, int nResult)
{
    switch (nResult)
    {
    case 0:
        sub_00000001402DD770(pStream, "Success", 7);
        break;
    case 1:
        sub_00000001402DD770(pStream, "Pending", 7);
        break;
    case 2:
        sub_00000001402DD770(pStream, "Canceled", 8);
        break;
    case 3:
        sub_00000001402DD770(pStream, "Internal Error", 14);
        break;
    case 4:
        sub_00000001402DD770(pStream, "Bad url", 7);
        break;
    case 5:
        sub_00000001402DD770(pStream, "Failed to write file", 20);
        break;
    case 6:
        sub_00000001402DD770(pStream, "Connection Failed", 17);
        break;
    case 7:
        sub_00000001402DD770(pStream, "Timeout", 7);
        break;
    case 8:
        sub_00000001402DD770(pStream, "HTTP Failed", 11);
        break;
    case 9:
        sub_00000001402DD770(pStream, "404 File Not Found", 18);
        break;
    }
    return pStream;
}
