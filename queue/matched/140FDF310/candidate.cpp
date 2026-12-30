struct CRITICAL_SECTION { void* p[5]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);


struct Tree_140FDF310;
extern const char g_00000001418AB598[];   // 0x00000001418AB598

struct Ray_140FDF310
{
    float a[22];                            // 0x00
};
struct Matrix_140FDF310
{
    float a[16];                            // 0x00
};
// One search through a mesh's tree.
struct Search_140FDF310
{
    Ray_140FDF310 tRay;                     // 0x00
    Matrix_140FDF310 tMatrix;               // 0x58
    void* p98;                              // 0x98
    const void* pName;                      // 0xA0
    const void* pColumns;                   // 0xA8
    void* pA0;                              // 0xB0
    void* pA8;                              // 0xB8

    Search_140FDF310() {}
    Search_140FDF310(const Ray_140FDF310& r, const Matrix_140FDF310& m, const void* n, const void* c, void* const& a, void* const& b) : tRay(r), tMatrix(m), p98(nullptr), pName(n), pColumns(c), pA0(a), pA8(b) {}
};
bool sub_000000014104F0E0(Tree_140FDF310* pTree, Search_140FDF310& tSearch, bool bAll);   // 0x000000014104F0E0

struct Mesh_140FDF310
{
    virtual void V00();
    virtual bool Build(void* p, bool b);    // +0x08

    char a08[0x8];
    char aColumns[0x140];                   // 0x10
    Tree_140FDF310* pTree;                  // 0x150
    char a158[0x48];
    CRITICAL_SECTION tLock;                 // 0x1A0

    void sub_0000000140FDF310(void* p2, const Ray_140FDF310& tRay, const Matrix_140FDF310& tMatrix, void* p5, void* p6);   // 0x0000000140FDF310
};
struct Guard_140FDF310
{
    CRITICAL_SECTION* p;

    Guard_140FDF310(CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~Guard_140FDF310() { LeaveCriticalSection(p); }
};

// Runs a search through the mesh's tree; builds the tree first when it has none yet.
// 0x0000000140FDF310
void Mesh_140FDF310::sub_0000000140FDF310(void* p2, const Ray_140FDF310& tRay, const Matrix_140FDF310& tMatrix, void* p5, void* p6)
{
    if (!pTree)
    {
        Guard_140FDF310 tGuard(&tLock);
        if (!pTree)
        {
            Build(nullptr, true);
            if (!pTree)
                return;
        }
    }
    Search_140FDF310 tSearch(tRay, tMatrix, g_00000001418AB598, aColumns, p5, p6);
    sub_000000014104F0E0(pTree, tSearch, true);
}
