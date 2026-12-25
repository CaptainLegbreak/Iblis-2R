struct Point { int x, y; };
#include <atomic>
extern bool g_0000000141DCF25F;   // 0x0000000141DCF25F
// iblis: differs the same object, under the type this unit uses
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
// iblis: differs the same object, under the type this unit uses
extern bool g_0000000141DEBB2F;   // 0x0000000141DEBB2F
extern std::atomic<bool> g_0000000141D39C9A;   // 0x0000000141D39C9A
// iblis: differs the same object, under the type this unit uses
template<class T> __forceinline bool IsFree(const T& b) { return !b; }
struct BoolBox { bool b; __forceinline operator bool() const { return b; } };
__forceinline bool sub_000000014015F0C0() { return g_0000000141DCF25F ? g_0000000141DEBB2D && !g_0000000141DEBB2F : (g_0000000141DEBB2C || g_0000000141DEBB2D) && !g_0000000141DEBB2F && !g_0000000141D39C9A.load(std::memory_order_relaxed); }
struct Widget_140610730;
void sub_0000000140610570(Widget_140610730* pView, bool bKeep);   // 0x0000000140610570
struct Owner_67FF80;
void sub_00000001406105E0(Owner_67FF80* owner);   // 0x00000001406105E0
struct ListView_14060F980;
struct ScrollView_140642B60;
void sub_0000000140642B60(ScrollView_140642B60* pView);   // 0x0000000140642B60
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30

struct Data_14060F980
{
    char pad00[0x60];
    int nCount;                             // 0x60
};

struct ListView_14060F980
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool HitTest(Point tCursor);    // 0x40
    char pad008[0xD8 - 0x08];
    Data_14060F980* pData;                  // 0xD8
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
            sub_00000001406105E0((Owner_67FF80*)this);
        }
    }
    void Update();
};

// 0x000000014060F980
void ListView_14060F980::Update()
{
    if (bVisible && sub_000000014015F0C0())
    {
        Point tCursor = (*(Point*)&g_0000000141DEBB30);
        if (tCursor.x != tLastCursor.x || tCursor.y != tLastCursor.y || nHover == -1)
        {
            typedef bool (*HitTestFn)(ListView_14060F980*, Point);
            HitTestFn pfnHitTest = (*reinterpret_cast<HitTestFn**>(this))[8];
            Point tAt = { tCursor.x, tCursor.y };
            if (pfnHitTest(this, tAt))
                sub_0000000140610570((Widget_140610730*)this, true);
            else
                ClearHover();
            tLastCursor = tCursor;
        }
    }
    if (!pData->nCount)
        ClearHover();
    sub_00000001406105E0((Owner_67FF80*)this);
    sub_0000000140642B60(reinterpret_cast<ScrollView_140642B60*>(this));
}
