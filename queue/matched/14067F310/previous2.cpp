struct Point { int x, y; };
bool sub_000000014015F0C0();   // 0x000000014015F0C0
struct View_1406B2F30;
void sub_000000014067FF10(View_1406B2F30* pView, bool bKeep);   // 0x000000014067FF10
struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80
struct ListView_14067F310;
struct Player_140CF9570;
void sub_00000001406B2320(Player_140CF9570* pView);   // 0x00000001406B2320
extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs the cursor position the game keeps there, read as its two coordinates

struct Data_14067F310
{
    char pad00[0x60];
    int nCount;                             // 0x60
};

struct ListView_14067F310
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool HitTest(Point tCursor);    // 0x40
    char pad008[0xD8 - 0x08];
    Data_14067F310* pData;                  // 0xD8
    char pad0E0[0x100 - 0xE0];
    bool bVisible;                          // 0x100
    char pad101[0x110 - 0x101];
    bool bHoverable;                        // 0x110
    char pad111[0x148 - 0x111];
    int nHover;                             // 0x148
    char pad14C[0x178 - 0x14C];
    Point tLastCursor;                      // 0x178

    void ClearHover()
    {
        if (bHoverable && nHover != -1)
        {
            nHover = -1;
            sub_000000014067FF80((Owner_67FF80*)this);
        }
    }
    void Update();
};

// 0x000000014067F310
void ListView_14067F310::Update()
{
    if (bVisible && sub_000000014015F0C0())
    {
        Point tCursor = (*(Point*)&g_0000000141EDADD0);
        if (tCursor.x != tLastCursor.x || tCursor.y != tLastCursor.y || nHover == -1)
        {
            typedef bool (*HitTestFn)(ListView_14067F310*, Point);
            HitTestFn pfnHitTest = (*reinterpret_cast<HitTestFn**>(this))[8];
            Point tAt = { tCursor.x, tCursor.y };
            if (pfnHitTest(this, tAt))
                sub_000000014067FF10((View_1406B2F30*)this, true);
            else
                ClearHover();
            tLastCursor = tCursor;
        }
    }
    if (!pData->nCount)
        ClearHover();
    sub_000000014067FF80((Owner_67FF80*)this);
    sub_00000001406B2320(reinterpret_cast<Player_140CF9570*>(this));
}
