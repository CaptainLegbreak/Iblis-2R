extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Triple_141412E70 { void* a; void* b; void* c; };
struct Obj_141412E70 { void* p0; char* pText; unsigned long long nLength; char pad18[0x18]; int nFlags; int pad34; Triple_141412E70 tState; void Reset(); };

// 0x0000000141412E70
void Obj_141412E70::Reset()
{
    if (nFlags & 0x1F)
        memset(&tState, 0, sizeof(tState));
    memset(&nFlags, 0, sizeof(nFlags));
    *pText = 0;
    nLength = 0;
}
