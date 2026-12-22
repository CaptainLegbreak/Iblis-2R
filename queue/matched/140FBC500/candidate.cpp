#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
    SharedRef_0000000140614050(Shared_0000000140614050* p) : pShared(p)
    {
        if (p)
            ++(*(std::atomic<int>*)(&p->nRefs));
    }
    ~SharedRef_0000000140614050()
    {
        Shared_0000000140614050* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

namespace
{
struct Size_140FBC500
{
    float v[2];

    Size_140FBC500() {}
    Size_140FBC500(float x, float y)
    {
        v[0] = x;
        v[1] = y;
    }
};

struct View_140FBC500
{
    __declspec(noinline) Size_140FBC500 GetSize() const;

    char unk0x000[0x138];
    Shared_0000000140614050* pContent;      // 0x138
    char unk0x140[0x4];
    int n144;                               // 0x144
    float* pValues;                         // 0x148
    unsigned int n150;                      // 0x150
    char unk0x154[0x1A8 - 0x154];
    bool bEmpty;                            // 0x1A8
    bool bLocked;                           // 0x1A9
    char unk0x1AA[0x2];
    Size_140FBC500 tSize;                   // 0x1AC
    char unk0x1B4[0x4];
    char tLayout[0x8];                      // 0x1B8
};

// The first and the last value, or zeros when there are none. Defined here, never inlined, so that the registers
// it leaves alone are known.
// 0x0000000140FBC630
Size_140FBC500 View_140FBC500::GetSize() const
{
    return n150 == 0 ? Size_140FBC500(0.0f, 0.0f) : Size_140FBC500(pValues[0], pValues[n150 - 1]);
}
}

void sub_0000000140FBC6A0(View_140FBC500* pView, Shared_0000000140614050* pContent);   // 0x0000000140FBC6A0
void sub_00000001407F3520(void* pLayout);   // 0x00000001407F3520
void sub_00000001407EC940(View_140FBC500* pView);   // 0x00000001407EC940
// iblis: differs the original passes the view here

// Unless locked: updates the empty flag and the size, refreshes the content (holding a reference to it) and the
// layout, and rebuilds when the empty flag changed or when asked to.
// 0x0000000140FBC500
bool sub_0000000140FBC500(View_140FBC500* pView, bool bForce)
{
    if (pView->bLocked)
        return true;
    bool bEmpty = pView->n150 == 0;
    bool bWasEmpty = pView->bEmpty;
    if (bEmpty != bWasEmpty)
        pView->bEmpty = bEmpty;
    pView->tSize = pView->GetSize();
    SharedRef_0000000140614050 tContent(pView->pContent);
    if (tContent.pShared && pView->n144 == 0)
        sub_0000000140FBC6A0(pView, tContent.pShared);
    sub_00000001407F3520(pView->tLayout);
    if (bEmpty != bWasEmpty || bForce)
        sub_00000001407EC940(pView);
    return true;
}
