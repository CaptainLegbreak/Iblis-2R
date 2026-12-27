// The Debug build's source for this function (Iblis-2R-Debug 0x14350C650) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

int sub_0000000140AACBC0(void*, void*, void*, int, int);   // 0x0000000140AACBC0

// 0x0000000140AACCD0
int sub_0000000140AACCD0(void* dest, int* destsize, void* pArg3, int sourcesize, int* hint, unsigned int optimization)
{
    int compression;
    switch (optimization)
    {
    case 1:
        compression = 9;
        break;
    case 2:
        compression = 1;
        break;
    default:
        compression = -1;
    }
    int finalsize = *destsize;
    if (sub_0000000140AACBC0(dest, &finalsize, pArg3, sourcesize, compression))
        return 0;
    *destsize = finalsize;
    *hint = 0;
    return 1;
}
