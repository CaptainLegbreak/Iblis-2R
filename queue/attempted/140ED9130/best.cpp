// Runs one command of a pixel stream: finds the two images it names, their formats' sizes, and hands them to the converter.
struct Format_140ED9130
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
    char aUnk08[0x18];
};
extern const Format_140ED9130 g_000000014165B13C[];   // 0x000000014165B13C
extern const int g_00000001416CE7E0[];   // 0x00000001416CE7E0

struct Command_140ED9130
{
    unsigned char aUnk00[2];                // 0x00
    unsigned char nLow;                     // 0x02
    unsigned char nHigh;                    // 0x03
    int nTarget;                            // 0x04
    int nSource;                            // 0x08
};
struct State_140ED9130
{
    char aUnk00[0x10];
    void** aTables[4];                      // 0x10
    int nCount;                             // 0x30
};
struct Machine_140ED9130
{
    char aUnk00[0x10];
    State_140ED9130* pState;                // 0x10
};
void sub_0000000140ED8790(void* pTarget, int nTargetHeight, int nTargetSize, void* pSource, int nSourceHeight, int nStride, int nCount, int nWhich, int nSourceWidth);   // 0x0000000140ED8790

inline unsigned int Set_140ED9130(int n) { return (n >> 21) & 3; }
inline unsigned int Item_140ED9130(int n) { return n & 0x1FFFFF; }
inline unsigned int FormatOf_140ED9130(int n) { return (n >> 24) & 0x3F; }

inline void* ItemPtr(State_140ED9130* pState, int n) { return pState->aTables[Set_140ED9130(n)][Item_140ED9130(n)]; }
inline void** ItemAt(State_140ED9130* pState, int n) { return &pState->aTables[Set_140ED9130(n)][Item_140ED9130(n)]; }
inline int Size(int n) { return g_00000001416CE7E0[FormatOf_140ED9130(n)]; }
inline int Wid(int n) { return g_000000014165B13C[FormatOf_140ED9130(n)].nWidth; }
inline int Hei(int n) { return g_000000014165B13C[FormatOf_140ED9130(n)].nHeight; }
inline bool Many(int n) { return Set_140ED9130(n) + 1 >= 3; }
inline int Count(State_140ED9130* pState, int n) { return Many(n) ? pState->nCount : 1; }
inline int Stride(int n) { return Many(n) ? Size(n) : 0; }
// 0x0000000140ED9130
int sub_0000000140ED9130(Machine_140ED9130* pThis, Command_140ED9130* pCommand)
{
    State_140ED9130* pState = pThis->pState;
    const int nWhich = pCommand->nLow | ((pCommand->nHigh & 0xF0) << 4);
    const int nSource = pCommand->nSource;
    const int nTarget = pCommand->nTarget;
    void** ppTarget = ItemAt(pState, nTarget);
    void** ppSource = ItemAt(pState, nSource);
    const int nCount = Count(pState, nTarget);
    const int nStride = Stride(nSource);
    sub_0000000140ED8790(*ppTarget, Hei(nTarget), Size(nTarget), *ppSource, Hei(nSource), nStride, nCount, nWhich, Wid(nSource));
    return 12;
}
