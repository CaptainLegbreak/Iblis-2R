
#include <cstring>

struct FT_Module_Class_140970020
{
    unsigned long long nModuleFlags;    // 0x00
    const char* pszModuleName;          // 0x08
};

struct FT_ModuleRec_140970020
{
    FT_Module_Class_140970020* pClazz;  // 0x00
};

struct FT_LibraryRec_140970020
{
    void* pMemory;                      // 0x00
    int nVersionMajor;                  // 0x08
    int nVersionMinor;                  // 0x0C
    int nVersionPatch;                  // 0x10
    unsigned int nModules;              // 0x14
    FT_ModuleRec_140970020* aModules[32]; // 0x18
};

struct FT_DriverRec_140970020
{
    void* pClazz;                       // 0x00
    FT_LibraryRec_140970020* pLibrary;  // 0x08
};

struct HinterFuncs_140970020
{
    void* (*pfnGetGlobals)(FT_ModuleRec_140970020* pModule);  // 0x00
};

struct FaceData_140970020
{
    char pad00[0x10D8];
    HinterFuncs_140970020* pHinterFuncs;  // 0x10D8
};

struct Face_140970020
{
    char pad00[0x90];
    FT_DriverRec_140970020* pDriver;    // 0x90
    char pad98[0x3A8 - 0x98];
    FaceData_140970020* pData;          // 0x3A8
};

struct Context_140970020
{
    Face_140970020* pFace;              // 0x00
};

inline FT_ModuleRec_140970020* FT_Get_Module_140970020(FT_LibraryRec_140970020* pLibrary, const char* pszName)
{
    FT_ModuleRec_140970020* pResult = nullptr;
    if (pLibrary)
    {
        FT_ModuleRec_140970020** ppCur = pLibrary->aModules;
        FT_ModuleRec_140970020** ppLimit = ppCur + pLibrary->nModules;
        for (; ppCur < ppLimit; ppCur++)
        {
            if (strcmp(ppCur[0]->pClazz->pszModuleName, pszName) == 0)
            {
                pResult = ppCur[0];
                break;
            }
        }
    }
    return pResult;
}

// 0x140970020
void* sub_0000000140970020(Context_140970020* pContext)
{
    Face_140970020* pFace = pContext->pFace;
    HinterFuncs_140970020* pFuncs = pFace->pData->pHinterFuncs;
    FT_ModuleRec_140970020* pModule = FT_Get_Module_140970020(pFace->pDriver->pLibrary, "pshinter");
    if (pModule && pFuncs && pFuncs->pfnGetGlobals)
    {
        return pFuncs->pfnGetGlobals(pModule);
    }
    return nullptr;
}
