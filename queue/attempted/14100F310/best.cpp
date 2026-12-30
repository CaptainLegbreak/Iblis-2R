extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Span_14100F310
{
    void* pData;                            // 0x00
    union { struct { unsigned int nCount; unsigned int nStride; }; unsigned long long n; };

    Span_14100F310() : pData(nullptr), n(0) {}
    bool Empty() const { return !pData || !nCount; }
};
struct Mesh_14100F310
{
    int nTopology;                          // 0x00
    char a04[0xC];
    unsigned int nIndices;                  // 0x10
    char a14[0x4];
    Span_14100F310 t18;                     // 0x18
    Span_14100F310 t28;                     // 0x28
    Span_14100F310 t38;                     // 0x38
    Span_14100F310 t48;                     // 0x48
    Span_14100F310 a58[10];                 // 0x58
    Span_14100F310 aF8[10];                 // 0xF8

    static __forceinline Span_14100F310 Get(const Span_14100F310* a, unsigned int n)
    {
        if (n != g_0000000141C48F60 && n < 10)
        {
            const Span_14100F310 t = a[n];
            if (!t.Empty())
                return t;
        }
        return a[0];
    }
    unsigned int Triangles() const
    {
        switch (nTopology)
        {
        case 0:
        {
            const int n = (int)nIndices - 2;
            return n < 0 ? 0 : n;
        }
        case 1:
            return nIndices / 3;
        default:
            return nIndices / 2;
        }
    }
};
struct Settings_14100F310
{
    char a00[0x94];
    int n94;                                // 0x94
    int n98;                                // 0x98
};
struct Flags_14100F310
{
    unsigned int nBits;

    Flags_14100F310() {}
    Flags_14100F310(unsigned int n) : nBits(n) {}
    bool Has(unsigned int n) const { return (nBits & n) != 0; }
    void Clear(unsigned int n) { nBits &= ~n; }
    void Set(unsigned int n, bool b) { if (b) nBits |= n; else nBits &= ~n; }
    Flags_14100F310 operator&(unsigned int n) const { return Flags_14100F310(nBits & n); }
    Flags_14100F310& operator&=(unsigned int n) { nBits &= n; return *this; }
    explicit operator bool() const { return nBits != 0; }
};
#define IFF1(B) if (this->nFlags.nBits & B)
#define CLR1(B) this->nFlags = Flags_14100F310(this->nFlags.nBits & ~B)
#define IFF2(B) const Flags_14100F310 nHad##B = this->nFlags; if (nHad##B.nBits & B)
#define CLR2(B) this->nFlags = Flags_14100F310(nHad##B.nBits & ~B)
#define IFF3(B) Flags_14100F310 nHad##B = this->nFlags; if (nHad##B.nBits & B)
#define CLR3(B) { nHad##B.nBits &= ~B; this->nFlags = nHad##B; }
#define IFF4(B) const unsigned int nHad##B = this->nFlags.nBits; if (nHad##B & B)
#define CLR4(B) this->nFlags.nBits = nHad##B & ~B
#define IFF5(B) if (Flags_14100F310 tHad = this->nFlags; tHad.nBits & B)
#define CLR5(B) this->nFlags = Flags_14100F310(tHad.nBits & ~B)
#define IFF6(B) if (this->nFlags.Has(B))
#define CLR6(B) this->nFlags.nBits &= ~B
#define IFF7(B) Flags_14100F310& nRef##B = this->nFlags; if (nRef##B.nBits & B)
#define CLR7(B) nRef##B = Flags_14100F310(nRef##B.nBits & ~B)
#define IFF8(B) if (this->nFlags.nBits & B)
#define CLR8(B) this->nFlags.nBits = this->nFlags.nBits & ~B
#define IFF9(B) if ((this->nFlags & B).nBits)
#define CLR9(B) this->nFlags = this->nFlags & ~B
struct Index_14100F310
{
    int nValue;
    Index_14100F310(int n) : nValue(n) {}
};
struct Draw_14100F310
{
    const Settings_14100F310* pSettings;    // 0x00
    const Mesh_14100F310* pMesh;            // 0x08
    void* p10;                              // 0x10
    Flags_14100F310 nFlags;                    // 0x18
    Index_14100F310 n1C;                               // 0x1C
    unsigned int nTriangles;                // 0x20
    int n24;                                // 0x24
    Span_14100F310 t28;                     // 0x28
    Span_14100F310 t38;                     // 0x38
    Span_14100F310 t48;                     // 0x48
    Span_14100F310 t58;                     // 0x58
    Span_14100F310 t68;                     // 0x68
    Span_14100F310 t78;                     // 0x78

    Draw_14100F310(const Mesh_14100F310* pMesh, const Settings_14100F310* pSettings, void* p10, unsigned int nFlags);   // 0x000000014100F310

    static __forceinline void H1(Flags_14100F310& f, unsigned int nBit, Span_14100F310& t, const Span_14100F310* a, unsigned int n)
    {
        if (f.nBits & nBit)
        {
            if (n == g_0000000141C48F60 || n >= 10 || (t = a[n], t.Empty()))
                t = a[0];
            if (t.Empty())
                f = Flags_14100F310(f.nBits & ~nBit);
        }
    }
    __forceinline void H2(unsigned int nBit, Span_14100F310& t, const Span_14100F310* a, unsigned int n)
    {
        if (nFlags.nBits & nBit)
        {
            if (n == g_0000000141C48F60 || n >= 10 || (t = a[n], t.Empty()))
                t = a[0];
            if (t.Empty())
                nFlags.nBits &= ~nBit;
        }
    }

    static __forceinline void Load(Span_14100F310& t, const Span_14100F310* a, unsigned int n)
    {
        if (n == g_0000000141C48F60 || n >= 10 || (t = a[n], t.Empty()))
            t = a[0];
    }
};

// Gathers what a mesh has of the vertex parts asked for; a part that is missing loses its flag.
// 0x000000014100F310
Draw_14100F310::Draw_14100F310(const Mesh_14100F310* pMesh, const Settings_14100F310* pSettings, void* p10, unsigned int nFlags)
    : pSettings(pSettings), pMesh(pMesh), p10(p10), nFlags(nFlags), n1C(0), nTriangles(pMesh->Triangles()), n24(0)
{
    const Index_14100F310 tNone(-1);
    const Index_14100F310 tZero(0);
    n1C = pMesh->nTopology == 1 ? tNone : tZero;
    IFF1(1)
    {
        t28 = pMesh->t18;
        if (t28.Empty())
            CLR1(1);
    }
    IFF1(2)
    {
        t38 = pMesh->t38;
        if (t38.Empty())
            CLR1(2);
    }
    IFF1(4)
    {
        t48 = pMesh->t48;
        if (t48.Empty())
            CLR1(4);
    }
    IFF1(8)
    {
        const unsigned int n = pSettings->n94;
        if (n == g_0000000141C48F60 || n >= 10 || (t58 = pMesh->a58[n], t58.Empty()))
            t58 = pMesh->a58[0];
        if (t58.Empty())
            CLR1(8);
    }
     IFF2(0x10)
    {
        const unsigned int n = pSettings->n98;
        if (n == g_0000000141C48F60 || n >= 10 || (t68 = pMesh->aF8[n], t68.Empty()))
            t68 = pMesh->aF8[0];
        if (t68.Empty())
            CLR2(0x10);
    }
     IFF2(0x20)
    {
        t78 = pMesh->t28;
        if (t78.Empty())
            CLR2(0x20);
    }

}
