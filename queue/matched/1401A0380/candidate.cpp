extern "C" float __cdecl roundf(float x);

struct D2UIRectStrc
{
    int nX;      // 0x00
    int nY;      // 0x04
    int nWidth;  // 0x08
    int nHeight; // 0x0C
};
struct Span_140C872D0;
extern Span_140C872D0 g_0000000141DEBB90;   // 0x0000000141DEBB90

struct UI
{
    char pad0x00[0xD0];
    void* group; // 0xD0
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8

void sub_0000000140133DD0(void* p0);   // 0x0000000140133DD0
void sub_00000001405ED370(void* p, bool b);    // 0x00000001405ED370
struct Widget;
Widget* sub_00000001401A0FC0(); // 0x00000001401A0FC0
struct Timer_14060AEF0;
void sub_000000014060AEF0(Timer_14060AEF0* pTimer); // 0x000000014060AEF0

struct Vec2_1401A0380
{
    float fX; // 0x00
    float fY; // 0x04
};

struct Cursor_1401A0380
{
    char pad00[0x18];
    Vec2_1401A0380 tPosition; // 0x18
};

template <class T>
static inline const T& Clamp(const T& value, const T& low, const T& high)
{
    return value < low ? low : high < value ? high
                                            : value;
}

// Clamps the cursor into the UI rectangle, moves the system cursor there, then refreshes the panel and the timer.
// 0x00000001401A0380
void sub_00000001401A0380(Cursor_1401A0380* pCursor)
{
    const D2UIRectStrc* pRect = (const D2UIRectStrc*)((unsigned char*)&g_0000000141DEBB90);
    Vec2_1401A0380* pPosition = &pCursor->tPosition;
    float fX = Clamp(pPosition->fX, (float)pRect->nX, (float)(pRect->nX + pRect->nWidth));
    float fY = Clamp(pPosition->fY, (float)pRect->nY, (float)(pRect->nY + pRect->nHeight));
    // non-original: a lambda around the code; the original probably inlined a helper here
    [&]() -> void
    {
    pPosition->fX = fX;
    pPosition->fY = fY;
    sub_0000000140133DD0((void*)(((unsigned long long)(unsigned int)(int)roundf(fY) << 32) | (unsigned int)(int)roundf(fX)));
    sub_00000001405ED370(g_0000000141E076A8->group, true);
    if (Widget* pWidget = sub_00000001401A0FC0())
        sub_000000014060AEF0((Timer_14060AEF0*)pWidget);
    }();
}
