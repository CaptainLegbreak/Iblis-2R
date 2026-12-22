extern "C" float __cdecl roundf(float x);

struct D2UIRectStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
extern unsigned char g_0000000141EDAE30[16]; // 0x0000000141EDAE30

struct UI
{
    char pad0x00[0xD0];
    void* pPanel;                           // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

void sub_000000014015FA50(unsigned long long); // 0x000000014015FA50
void sub_000000014065CCD0(void* p, bool b);   // 0x000000014065CCD0
struct Widget;
Widget* sub_00000001401E3850();   // 0x00000001401E3850
struct Timer_14067A890;
void sub_000000014067A890(Timer_14067A890* pTimer);   // 0x000000014067A890

struct Vec2_1401E2C10
{
    float fX;                               // 0x00
    float fY;                               // 0x04
};

struct Cursor_1401E2C10
{
    char pad00[0x18];
    Vec2_1401E2C10 tPosition;               // 0x18
};

template <class T>
static inline const T& Clamp(const T& value, const T& low, const T& high)
{
    return value < low ? low : high < value ? high : value;
}

// Clamps the cursor into the UI rectangle, moves the system cursor there, then refreshes the panel and the timer.
// 0x00000001401E2C10
void sub_00000001401E2C10(Cursor_1401E2C10* pCursor)
{
    const D2UIRectStrc* pRect = (const D2UIRectStrc*)g_0000000141EDAE30;
    Vec2_1401E2C10* pPosition = &pCursor->tPosition;
    float fX = Clamp(pPosition->fX, (float)pRect->nX, (float)(pRect->nX + pRect->nWidth));
    float fY = Clamp(pPosition->fY, (float)pRect->nY, (float)(pRect->nY + pRect->nHeight));
    pPosition->fX = fX;
    pPosition->fY = fY;
    sub_000000014015FA50(((unsigned long long)(unsigned int)(int)roundf(fY) << 32) | (unsigned int)(int)roundf(fX));
    sub_000000014065CCD0(g_0000000141EF6910->pPanel, true);
    if (Widget* pWidget = sub_00000001401E3850())
        sub_000000014067A890((Timer_14067A890*)pWidget);
}
