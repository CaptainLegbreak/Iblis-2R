// 0x0000000140580780  loads an object when the setting allows it, then hands it to one of two loaders
int sub_00000001414E6E40(const char*,const char*); // 0x00000001414E6E40

struct Setting_140580780
{
    char pad00[0x88];
    const char* szValue;                    // 0x88
    char pad90[0xB4 - 0x90];
    int nValue;                             // 0xB4

    bool IsOn() const
    {
        return nValue || !sub_00000001414E6E40(szValue, "t") || !sub_00000001414E6E40(szValue, "true");
    }
};
extern Setting_140580780* g_0000000141D278F0;   // 0x0000000141D278F0
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Object_140C24980;
int sub_0000000140C24980(Object_140C24980* pObject, int bLater);   // 0x0000000140C24980

struct Flags_140580780
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};
extern Flags_140580780* g_0000000141C814B8;   // 0x0000000141C814B8

struct Loader_140580780;
extern Loader_140580780 g_0000000141D26BC0;   // 0x0000000141D26BC0
int sub_000000014057F430(Loader_140580780* pLoader, Object_140C24980* pObject, int nA, int nB, void* pC, bool bE, int nD);   // 0x000000014057F430
int sub_0000000140580310(Loader_140580780* pLoader, Object_140C24980* pObject, int nA, int nB, void* pC, bool bE, int nD);   // 0x0000000140580310

// 0x0000000140580780
int sub_0000000140580780(Object_140C24980* pObject, int nA, int nB, void* pC, int nD, bool bE)
{
    if (!g_0000000141D278F0->IsOn())
        return 0;
    int nResult = 0;
    if (sub_0000000140C24980(pObject, 1.0f > g_0000000141DEF328))
    {
        if (g_0000000141C814B8->nSecond && g_0000000141C814B8->nFirst)
            nResult = sub_000000014057F430(&g_0000000141D26BC0, pObject, nA, nB, pC, bE, nD);
        else
            nResult = sub_0000000140580310(&g_0000000141D26BC0, pObject, nA, nB, pC, bE, nD);
    }
    return nResult;
}
