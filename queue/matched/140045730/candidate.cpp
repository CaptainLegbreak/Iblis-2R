struct Text_0000000140045730
{
    const char* szText;
    unsigned long long nLength;
};

struct Object_0000000140045730
{
    const void* pVtable;
};

int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000140AA93B0(Object_0000000140045730* pObject, Text_0000000140045730* pName, int nA, int nB, void* pExtra);   // 0x0000000140AA93B0
void sub_000000014152FB50();   // 0x000000014152FB50
extern const char g_0000000141689838[];   // 0x0000000141689838
extern Object_0000000140045730 g_0000000141D643B0;   // 0x0000000141D643B0

// 0x0000000140045730
void sub_0000000140045730()
{
    {
        Text_0000000140045730 tName = { "", 0 };
        sub_0000000140AA93B0(&g_0000000141D643B0, &tName, 0, 0, nullptr);
    }
    g_0000000141D643B0.pVtable = g_0000000141689838;
    atexit(sub_000000014152FB50);
}
