void sub_0000000140B75F70(unsigned int nResult, const char* pMessage);   // 0x0000000140B75F70

// Maps a platform result code to the store's own result value.
// 0x0000000140B74B50
unsigned char sub_0000000140B74B50(unsigned int nResult)
{
    switch (nResult)
    {
    case 0:
        return 0;
    case 2:
    case 3:
        return 4;
    case 5:
        return 5;
    case 0x26:
        return 6;
    case 0x3E3:
        return 3;
    default:
        sub_0000000140B75F70(nResult, "Encountered an unexpected result.");
        return 7;
    }
}
