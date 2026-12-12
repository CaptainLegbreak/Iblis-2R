struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pFile);
extern _iobuf* g_0000000141EDBA48;   // 0x0000000141EDBA48

// 0x0000000140250B00
void sub_0000000140250B00()
{
    if (g_0000000141EDBA48)
    {
        fclose(g_0000000141EDBA48);
        g_0000000141EDBA48 = 0;
    }
}
