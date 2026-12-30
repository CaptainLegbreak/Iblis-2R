struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
};
struct Array_14005CE30
{
    String_1400357E0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10  the top bit marks storage the array does not own
    unsigned long long bNotOwned : 1;

    void Append(const String_1400357E0& tValue);   // 0x000000014009FDE0
};
void* sub_00000001400A58C0(void* pArray, const void* pFrom);   // 0x00000001400A58C0
void sub_00000001400A0CD0();   // 0x00000001400A0CD0

// A run of items.
struct Span_140C3F140
{
    const String_1400357E0* pData;          // 0x00
    long long nSize;                        // 0x08

    Span_140C3F140(const String_1400357E0* p, long long n) : pData(p), nSize(n) {}
    const String_1400357E0* begin() const { return pData; }
    const String_1400357E0* end() const { return pData + nSize; }
};

// Up to sixteen file names, as the panel's layout gives them.
struct PathList_140C3F140
{
    String_1400357E0 aPaths[16];            // 0x000
    int nPaths;                             // 0x280
};
struct LayerLayout_140C3F140
{
    PathList_140C3F140 tPaths;              // 0x000
    PathList_140C3F140 tMiniPaths;          // 0x288
};

// The file names of one automap layer, for the large and for the small map.
struct LayerPaths_140C3F140
{
    LayerPaths_140C3F140();   // 0x0000000140C3F300
    // iblis: differs a constructor
    ~LayerPaths_140C3F140();   // 0x0000000140C3F320
    // iblis: differs a destructor

    Array_14005CE30 tPaths;                 // 0x00
    Array_14005CE30 tMiniPaths;             // 0x18
};

struct Layer_140C3F140
{
    Array_14005CE30 tPaths;                 // 0x00
    Array_14005CE30 tMiniPaths;             // 0x18
    char pad30[0x28];
};
extern Layer_140C3F140 g_0000000141D22920[4];   // 0x0000000141D22920
// iblis: differs the callee walks these as four 0x58-byte layers; this unit names their two path lists
static int g_00000001418E5CE8;   // 0x00000001418E5CE8
static int g_00000001418E5CEC;   // 0x00000001418E5CEC
static int g_0000000141DDF16C;   // 0x0000000141DDF16C

// Inlined across files (LTCG).
inline void AUTOMAP_SetLayers(const LayerPaths_140C3F140* pPaths)
{
    for (int i = 0; i < 4; ++i)
    {
        sub_00000001400A58C0(&g_0000000141D22920[i].tPaths, &pPaths[i].tPaths);
        sub_00000001400A58C0(&g_0000000141D22920[i].tMiniPaths, &pPaths[i].tMiniPaths);
    }
    sub_00000001400A0CD0();
}
inline void AUTOMAP_SetSize(int nWidth, int nHeight)
{
    g_00000001418E5CE8 = nWidth;
    g_00000001418E5CEC = nHeight;
}
inline void AUTOMAP_SetOpacity(float fOpacity)
{
    g_0000000141DDF16C = (int)(fOpacity * 255.0f);
}

struct AutoMapPanel_140C3F140
{
    void ApplyLayout();

    char pad0000[0x168];
    LayerLayout_140C3F140 aLayers[4];       // 0x0168
    char pad15A8[0x2C];
    int nWidth;                             // 0x15D4
    int nHeight;                            // 0x15D8
    float fOpacity;                         // 0x15DC
};

// Hands the panel's settings to the automap: the file names of its four layers, two sizes and a share of 255.
// 0x0000000140C3F140
void AutoMapPanel_140C3F140::ApplyLayout()
{
    LayerPaths_140C3F140 aPaths[4];
    for (int i = 0; i < 4; ++i)
    {
        const LayerLayout_140C3F140& tIn = aLayers[i];
        LayerPaths_140C3F140& tOut = aPaths[i];
        for (const String_1400357E0& tPath : Span_140C3F140(tIn.tPaths.aPaths, tIn.tPaths.nPaths))
            tOut.tPaths.Append(tPath);
        for (const String_1400357E0& tPath : Span_140C3F140(tIn.tMiniPaths.aPaths, tIn.tMiniPaths.nPaths))
            tOut.tMiniPaths.Append(tPath);
    }
    AUTOMAP_SetLayers(aPaths);
    AUTOMAP_SetSize(nWidth, nHeight);
    AUTOMAP_SetOpacity(fOpacity);
}
