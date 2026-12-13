struct Sub { void* p0; void* p8; };
struct Defaults { char pad[0x18]; void* pDefault; };
extern Defaults* g_0000000141E0FF08;   // 0x0000000141E0FF08
int sub_00000000x14118F2C0(void* p);   // 0x00000000x14118F2C0
int sub_0000000140A6CFB0(Sub** pp);   // 0x0000000140A6CFB0
struct Msg { void* vt; Sub* pUnknown; unsigned nHasBits; int nCachedSize; void* pChild; };

// 0x0000000141215F00
int sub_0000000141215F00(Msg* m)
{
    int n = 0;
    unsigned bits = m->nHasBits;
    if ((unsigned char)bits && (bits & 1))
    {
        void* c = m->pChild;
        if (!c)
            c = g_0000000141E0FF08->pDefault;
        n = sub_00000000x14118F2C0(c) + 1;
    }
    if (m->pUnknown && m->pUnknown->p8)
        n += sub_0000000140A6CFB0(&m->pUnknown);
    m->nCachedSize = n;
    return n;
}
