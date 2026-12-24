// PCRE JIT allocate_stack: moves the JIT stack pointer down by nSize words and adds a stub
// that jumps out to grow the stack when it passes the limit.

struct Pool_141263620;
struct Node_141267930;
struct Context_141267930;

struct Context_14126A550
{
    int nError;                         // 0x00
};

struct Stub_14126A5F0
{
    void* pStart;                       // 0x00
    Node_141267930* pQuit;              // 0x08
    Stub_14126A5F0* pNext;              // 0x10
};

struct Common_14126A5F0
{
    Context_14126A550* pContext;        // 0x00
    unsigned char aPad08[0x108];        // 0x08
    Stub_14126A5F0* pStubs;             // 0x110
};

void* sub_0000000141263620(Pool_141263620* pPool, unsigned long long nSize);   // 0x0000000141263620
typedef int sljit_s32;
typedef long long sljit_sw;
sljit_s32 sub_0000000141267490(Context_14126A550* compiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141267490
struct Jump_1412679C0;
Jump_1412679C0* sub_0000000141268050(Context_14126A550* compiler, sljit_s32 type, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x0000000141268050
Node_141267930* sub_0000000141267930(Context_141267930* pContext);   // 0x0000000141267930

// 0x000000014126A5F0
void sub_000000014126A5F0(Common_14126A5F0* pCommon, int nSize)
{
    Context_14126A550* pContext = pCommon->pContext;
    sub_0000000141267490(pContext, 0x62, 2, 0, 2, 0, 0x40, (unsigned long long)(nSize * 8LL));
    void* pJump = ((void*)sub_0000000141268050(pContext, 2, 2, 0, 0xb, 0));
    Context_14126A550* pCompiler = pCommon->pContext;
    if (pCompiler->nError == 0)
    {
        Stub_14126A5F0* pItem = (Stub_14126A5F0*)sub_0000000141263620(reinterpret_cast<Pool_141263620*>(pCompiler), sizeof(Stub_14126A5F0));
        if (pItem)
        {
            pItem->pStart = pJump;
            pItem->pQuit = sub_0000000141267930(reinterpret_cast<Context_141267930*>(pCompiler));
            pItem->pNext = pCommon->pStubs;
            pCommon->pStubs = pItem;
        }
    }
}
