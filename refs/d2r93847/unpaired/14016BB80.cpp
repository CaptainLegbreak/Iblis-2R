// 0x000000014016BB80  D2Client\src\Quest\ProgressionHelper.cpp: clear two 41-entry flag tables
// The compiler adds the bounds check (__report_rangecheckfailure) itself.
extern bool g_0000000142A8D010[41];   // 0x0000000142A8D010
extern bool g_0000000142A8D040[41];   // 0x0000000142A8D040

// 0x000000014016BB80
void sub_000000014016BB80_Reset()
{
    for (int i = 0; i < 41; ++i)
    {
        g_0000000142A8D010[i] = false;
        g_0000000142A8D040[i] = false;
    }
}
