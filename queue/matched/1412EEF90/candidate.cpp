// PCRE JIT allocate_stack: moves the JIT stack pointer down by nSize words and adds a stub
// that jumps out to grow the stack when it passes the limit.

struct Pool_1412E8100;
struct Node_1412EC410;
struct Context_1412EC410;

struct Context_1412EEEF0
{
    int nError;                         // 0x00
};

struct Stub_1412EEF90
{
    void* pStart;                       // 0x00
    Node_1412EC410* pQuit;              // 0x08
    Stub_1412EEF90* pNext;              // 0x10
};

struct Common_1412EEF90
{
    Context_1412EEEF0* pContext;        // 0x00
    unsigned char aPad08[0x108];        // 0x08
    Stub_1412EEF90* pStubs;             // 0x110
};

void* sub_00000001412E8100(Pool_1412E8100* pPool, unsigned long long nSize);   // 0x00000001412E8100
typedef int sljit_s32;
typedef long long sljit_sw;
sljit_s32 sub_00000001412EBF70(Context_1412EEEF0* compiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EBF70
struct Jump_1412EC4A0;
Jump_1412EC4A0* sub_00000001412EC9F0(Context_1412EEEF0* compiler, sljit_s32 type, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EC9F0
Node_1412EC410* sub_00000001412EC410(Context_1412EC410* pContext);   // 0x00000001412EC410

// 0x00000001412EEF90
void sub_00000001412EEF90(Common_1412EEF90* pCommon, int nSize)
{
    Context_1412EEEF0* pContext = pCommon->pContext;
    sub_00000001412EBF70(pContext, 0x62, 2, 0, 2, 0, 0x40, (unsigned long long)(nSize * 8LL));
    void* pJump = ((void*)sub_00000001412EC9F0(pContext, 2, 2, 0, 0xb, 0));
    Context_1412EEEF0* pCompiler = pCommon->pContext;
    if (pCompiler->nError == 0)
    {
        Stub_1412EEF90* pItem = (Stub_1412EEF90*)sub_00000001412E8100(reinterpret_cast<Pool_1412E8100*>(pCompiler), sizeof(Stub_1412EEF90));
        if (pItem)
        {
            pItem->pStart = pJump;
            pItem->pQuit = sub_00000001412EC410(reinterpret_cast<Context_1412EC410*>(pCompiler));
            pItem->pNext = pCommon->pStubs;
            pCommon->pStubs = pItem;
        }
    }
}
