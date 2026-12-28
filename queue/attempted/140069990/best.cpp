struct Settings_077F30
{
    char pad00[0x5C];
    bool b5C;                               // 0x5C
    int n60;                                // 0x60
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_00000001418E5188;   // 0x00000001418E5188
extern unsigned char g_0000000141C79044;   // 0x0000000141C79044
extern int g_0000000141C7909C;   // 0x0000000141C7909C
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct Unit
{
    char pad000[0x124];
    unsigned int flags;                     // 0x124
};
Unit* sub_0000000140236D60(unsigned char nVersion, int nType);   // 0x0000000140236D60
struct D2UnitStrc;
D2UnitStrc* sub_0000000140067E60(void* pUnit, int nId, int nClassId, int nX, int nY, int nType, int nMode, bool bFlag);   // 0x0000000140067E60
struct Place_140069990
{
    int nId;                                // 0x00
    int n04;                                // 0x04
    int nClassId;                           // 0x08
    int n0C;                                // 0x0C
    int nX;                                 // 0x10
    int n14;                                // 0x14
    int nY;                                 // 0x18
    int n1C;                                // 0x1C
    void* p20;
    void* p28;                 // 0x20
    int nType;                              // 0x30
    int n34;                                // 0x34
};
struct Options_140069990
{
    unsigned char b00;                               // 0x00
    bool b01;                               // 0x01
    int n04;                                // 0x04
    unsigned char n08;                      // 0x08
};
void sub_00000001400692E0(Place_140069990* pPlace, void* p1, void* p2, void* p3, short n4, int n5, Options_140069990* pOptions);   // 0x00000001400692E0
inline unsigned char GetKind_140069990(int nMode)
{
    switch (nMode)
    {
    case 0:
        return 3;
    case 5:
    case 6:
        return 1;
    case 7:
    case 8:
        return 2;
    default:
        return 0;
    }
}
inline int GetScale_140069990(int nMode)
{
    switch (nMode)
    {
    case 1:
    case 2:
        return g_0000000141D22448->n60;
    default:
        return 1;
    }
}
inline Options_140069990 GetOptions_140069990()
{
    Options_140069990 tOptions;
    tOptions.b00 = g_0000000141C79044;
    tOptions.n08 = GetKind_140069990(g_0000000141C7909C);
    tOptions.b01 = g_0000000141D22448->b5C;
    tOptions.n04 = GetScale_140069990(g_0000000141C7909C);
    return tOptions;
}
inline void Place(Place_140069990* pPlace, Options_140069990 tOptions)
{
    sub_00000001400692E0(pPlace, nullptr, nullptr, nullptr, 0, 1, &tOptions);
}

// Makes a unit that only this client knows, with the next number of its own.
// 0x0000000140069990
void sub_0000000140069990(int nClassId, int nX, int nY, int nType, int nMode)
{
    const int nNext = g_00000001418E5188 + 1;
    g_00000001418E5188 = nNext == -1 ? 0 : nNext;
    if (nType == 1)
    {
        Place_140069990 tPlace = {};
        tPlace.nId = g_00000001418E5188;
        tPlace.nClassId = nClassId;
        tPlace.nX = nX;
        tPlace.nY = nY;
        tPlace.nType = 1;
        Place(&tPlace, GetOptions_140069990());
    }
    else
    {
        Unit* pUnit = sub_0000000140236D60(g_0000000141C78ABF, nType);
        if (pUnit)
        {
            pUnit->flags |= 0x600000;
            sub_0000000140067E60(pUnit, g_00000001418E5188, nClassId, nX, nY, nType, nMode, false);
        }
    }
}
