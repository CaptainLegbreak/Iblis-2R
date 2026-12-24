struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pFile);
extern _iobuf* g_0000000141DEBFE8;   // 0x0000000141DEBFE8

// 0x000000014020B760
void sub_000000014020B760()
{
    if (g_0000000141DEBFE8)
    {
        fclose(g_0000000141DEBFE8);
        g_0000000141DEBFE8 = 0;
    }
}
