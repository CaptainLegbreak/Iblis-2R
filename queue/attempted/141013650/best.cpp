// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern int g_0000000141D38140;   // 0x0000000141D38140
struct S { float scale; float offset; int n8; int nC; __int64 count; };

// 0x0000000141013650
S* sub_0000000141013650(S* s)
{ S* l_s = s;
    l_s->scale = 1.0f;
    l_s->offset = 0.0f;
    l_s->n8 = 0; { void* q_; if (l_s->count) q_ = 0; else q_ = (void*)(l_s->count); if (q_) { _ReadWriteBarrier(); } }
    int c_n = g_0000000141D38140; int n = c_n;
    l_s->nC = n;
    l_s->count = 1;
    return l_s;
}
