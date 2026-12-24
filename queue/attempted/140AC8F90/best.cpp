// Loads the CDN loose file or patch index: a load that reports failure is logged; otherwise, unless the index is
// complete, the truncated-keys callback is told.
struct Callback_B2CA70{void*value;void(*function)(void*,void*,const char*);void*context;};
void sub_0000000140AB29D0(Callback_B2CA70*p,const char*text,void*,float ratio); // 0x0000000140AB29D0
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Source_140AC8F90;
struct LooseIndex_140AC8F90
{
    char pad00[0x1E];
    unsigned char nState;                   // 0x1E
    bool sub_0000000140AC80C0(void* pContext, const char* szPath, Source_140AC8F90* pSource, int nCount, bool bPatch);   // 0x0000000140AC80C0
};

struct Config_140AC8F90
{
    char pad00[0x90];
    char tFiles[0x10];                      // 0x90
    int nFiles;                             // 0xA0
    char padA4[4];
    char tPatches[0x10];                    // 0xA8
    int nPatches;                           // 0xB8
};

struct Context_140AC8F90
{
    char pad000[0x2A8];
    Callback_B2CA70 tTruncated;             // 0x2A8
};

struct Cdn_140AC8F90
{
    char pad00[8];
    Context_140AC8F90* pContext;            // 0x08
    char pad10[0x20];
    unsigned char nPathFlags;               // 0x30
    char pad31[7];
    union
    {
        char aPath[0x10];                   // 0x38
        const char* pPath;                  // 0x38
    };
    char pad48[0x170 - 0x48];
    LooseIndex_140AC8F90 tFiles;            // 0x170
    char pad18E[0x1D0 - 0x170 - sizeof(LooseIndex_140AC8F90)];
    LooseIndex_140AC8F90 tPatches;          // 0x1D0

    const char* Path() const { return (nPathFlags & 1) ? aPath : pPath; }
    bool LoadLoose(Config_140AC8F90* pConfig, bool bPatch);
};

// 0x0000000140AC8F90
bool Cdn_140AC8F90::LoadLoose(Config_140AC8F90* pConfig, bool bPatch)
{
    Source_140AC8F90* pSource = (Source_140AC8F90*)(bPatch ? pConfig->tPatches : pConfig->tFiles);
    const int nCount = bPatch ? pConfig->nPatches : pConfig->nFiles;
    LooseIndex_140AC8F90* pIndex = bPatch ? &tPatches : &tFiles;
    const bool bFailed = pIndex->sub_0000000140AC80C0(pContext, Path(), pSource, nCount, bPatch);
    if (bFailed)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to initialize CDN loose %s index.", bPatch ? "patch" : "file");
        return bFailed;
    }
    if (pIndex->nState != 0x10)
    {
        if (bPatch)
            sub_0000000140AB29D0(&pContext->tTruncated, "cdn_index_set.truncated_loose_patch_keys", nullptr, 1.0f);
        else
            sub_0000000140AB29D0(&pContext->tTruncated, "cdn_index_set.truncated_loose_file_keys", nullptr, 1.0f);
    }
    return false;
}
