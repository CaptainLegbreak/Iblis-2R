// 0x00000001405EF580  loads an object when the setting allows it, then hands it to one of two loaders
int sub_0000000141575480(const char*,const char*); // 0x0000000141575480
extern const char g_0000000141755380[];   // 0x0000000141755380

struct Setting_1405EF580
{
    char pad00[0x88];
    const char* szValue;                    // 0x88
    char pad90[0xB4 - 0x90];
    int nValue;                             // 0xB4

    bool IsOn() const
    {
        return nValue || !sub_0000000141575480(szValue, g_0000000141755380) || !sub_0000000141575480(szValue, "true");
    }
};
extern Setting_1405EF580* g_0000000141E16B70;   // 0x0000000141E16B70
// iblis: differs the setting object is typed here to read its value and flag; 0x140037260 only stores it
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct Object_140CA0490;
int sub_0000000140CA0490(Object_140CA0490* pObject, int bLater);   // 0x0000000140CA0490

struct Flags_1405EF580
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};
extern Flags_1405EF580* g_0000000141D706C8;   // 0x0000000141D706C8

struct Loader_1405EF580;
extern Loader_1405EF580 g_0000000141E15E40;   // 0x0000000141E15E40
int sub_00000001405EE230(Loader_1405EF580* pLoader, Object_140CA0490* pObject, int nA, int nB, void* pC, bool bE, int nD);   // 0x00000001405EE230
int sub_00000001405EF110(Loader_1405EF580* pLoader, Object_140CA0490* pObject, int nA, int nB, void* pC, bool bE, int nD);   // 0x00000001405EF110

// 0x00000001405EF580
int sub_00000001405EF580(Object_140CA0490* pObject, int nA, int nB, void* pC, int nD, bool bE)
{
    if (!g_0000000141E16B70->IsOn())
        return 0;
    int nResult = 0;
    if (sub_0000000140CA0490(pObject, 1.0f > g_0000000141EDE590))
    {
        if (g_0000000141D706C8->nSecond && g_0000000141D706C8->nFirst)
            nResult = sub_00000001405EE230(&g_0000000141E15E40, pObject, nA, nB, pC, bE, nD);
        else
            nResult = sub_00000001405EF110(&g_0000000141E15E40, pObject, nA, nB, pC, bE, nD);
    }
    return nResult;
}
