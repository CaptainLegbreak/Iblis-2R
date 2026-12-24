#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
    SharedRef_00000001405A5060(Shared_00000001405A5060* p) : pShared(p)
    {
        if (p)
            ++(*(std::atomic<int>*)(&p->nRefs));
    }
    ~SharedRef_00000001405A5060()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

namespace
{
struct Size_140F38230
{
    float v[2];

    Size_140F38230() {}
    Size_140F38230(float x, float y)
    {
        v[0] = x;
        v[1] = y;
    }
};

struct View_140F38230
{
    __declspec(noinline) Size_140F38230 GetSize() const;

    char unk0x000[0x138];
    Shared_00000001405A5060* pContent;      // 0x138
    char unk0x140[0x4];
    int n144;                               // 0x144
    float* pValues;                         // 0x148
    unsigned int n150;                      // 0x150
    char unk0x154[0x1A8 - 0x154];
    bool bEmpty;                            // 0x1A8
    bool bLocked;                           // 0x1A9
    char unk0x1AA[0x2];
    Size_140F38230 tSize;                   // 0x1AC
    char unk0x1B4[0x4];
    char tLayout[0x8];                      // 0x1B8
};

// The first and the last value, or zeros when there are none. Defined here, never inlined, so that the registers
// it leaves alone are known.
// 0x0000000140F38360
Size_140F38230 View_140F38230::GetSize() const
{
    return n150 == 0 ? Size_140F38230(0.0f, 0.0f) : Size_140F38230(pValues[0], pValues[n150 - 1]);
}
}

void sub_0000000140F383D0(View_140F38230* pView, Shared_00000001405A5060* pContent);   // 0x0000000140F383D0
void sub_0000000140782400(void* pLayout);   // 0x0000000140782400
void sub_000000014077B820(View_140F38230* pView);   // 0x000000014077B820
// iblis: differs the original passes the view here

// Unless locked: updates the empty flag and the size, refreshes the content (holding a reference to it) and the
// layout, and rebuilds when the empty flag changed or when asked to.
// 0x0000000140F38230
bool sub_0000000140F38230(View_140F38230* pView, bool bForce)
{
    if (pView->bLocked)
        return true;
    bool bEmpty = pView->n150 == 0;
    bool bWasEmpty = pView->bEmpty;
    if (bEmpty != bWasEmpty)
        pView->bEmpty = bEmpty;
    pView->tSize = pView->GetSize();
    SharedRef_00000001405A5060 tContent(pView->pContent);
    if (tContent.pShared && pView->n144 == 0)
        sub_0000000140F383D0(pView, tContent.pShared);
    sub_0000000140782400(pView->tLayout);
    if (bEmpty != bWasEmpty || bForce)
        sub_000000014077B820(pView);
    return true;
}
