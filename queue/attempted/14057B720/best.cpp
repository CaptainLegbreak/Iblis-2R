struct Rect_14057AE80
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
Rect_14057AE80 sub_000000014057AE80(const Rect_14057AE80& tRect);   // 0x000000014057AE80
struct UI
{
    char pad00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern bool g_0000000141DEF323;   // 0x0000000141DEF323
struct Value16_1401AFB00
{
    int aValues[4];                           // 0x00
};
extern Value16_1401AFB00 g_00000001418A7488;   // 0x00000001418A7488
struct IntArray_14020B9D0
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08

    int* InsertRange(int* pPosition, const int* pBegin, const int* pEnd);   // 0x00000001404B9ED0
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
// A command to clip what is drawn from now on.
struct ClipCommand_14057B720
{
    int nType;                              // 0x00
    Rect_14057AE80 tRect;                   // 0x04
};
// A drawing command of the old renderer; number 2 clips.
struct Item_14057BDC0
{
    int nType;                              // 0x00
    Rect_14057AE80 tRect;                   // 0x04
    Value16_1401AFB00 aColors[4];           // 0x14
    int nMode;                              // 0x54
    bool b58;                               // 0x58
    int a5C[3];                             // 0x5C
    int a68[4];                             // 0x68

    __forceinline Item_14057BDC0(int n) : nType(n), aColors{ g_00000001418A7488, g_00000001418A7488, g_00000001418A7488, g_00000001418A7488 }, nMode(3), b58(false), a5C{}, a68{} {}
    __forceinline Item_14057BDC0(int n, const Rect_14057AE80& t) : nType(n), tRect(t), aColors{ g_00000001418A7488, g_00000001418A7488, g_00000001418A7488, g_00000001418A7488 }, nMode(3), b58(false), a5C{}, a68{} {}
};
void sub_000000014057BDC0(void* pThis, const Item_14057BDC0& tValue);   // 0x000000014057BDC0
struct Device_14057B720
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void SetClip(const Rect_14057AE80* pRect);
};
struct DeviceHolder
{
    char pad00[0x20];
    Device_14057B720 tDevice;               // 0x20
};
struct Renderer
{
    void* p00;                              // 0x00
    DeviceHolder* holder;                   // 0x08
};
Renderer* sub_00000001404B1D20();   // 0x00000001404B1D20

// Whether the new interface draws; without one the scale tells.
inline bool IsModern()
{
    return g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
}

inline void AddClip(const Rect_14057AE80& t) { Item_14057BDC0 tItem(2, t); sub_000000014057BDC0(nullptr, tItem); }
inline void ClipModern(const Rect_14057AE80& tRect)
{
    ClipCommand_14057B720 tCommand;
    tCommand.nType = 1;
    tCommand.tRect = sub_000000014057AE80(tRect);
    IntArray_14020B9D0& tCommands = *(IntArray_14020B9D0*)((char*)sub_00000001407EA880() + 0x25FA0);
    tCommands.InsertRange(tCommands.pData + tCommands.nCount, (const int*)&tCommand, (const int*)(&tCommand + 1));
}
inline void ClipOld(const Rect_14057AE80& tRect)
{
    const Rect_14057AE80 tClip = sub_000000014057AE80(tRect);
    if (g_0000000141DEF323)
        AddClip(tClip);
    sub_00000001404B1D20()->holder->tDevice.SetClip(&tClip);
}
// Clips what is drawn from now on to a rectangle of the screen.
// 0x000000014057B720
void sub_000000014057B720(const Rect_14057AE80& tRect)
{
    if (IsModern())
        ClipModern(tRect);
    else
        ClipOld(tRect);
}
