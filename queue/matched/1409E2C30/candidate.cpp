extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);

struct FT_Module_Class_1409E2C30
{
    unsigned long long nModuleFlags;    // 0x00
    const char* pszModuleName;          // 0x08
};

struct FT_ModuleRec_1409E2C30
{
    FT_Module_Class_1409E2C30* pClazz;  // 0x00
};

struct FT_LibraryRec_1409E2C30
{
    void* pMemory;                      // 0x00
    int nVersionMajor;                  // 0x08
    int nVersionMinor;                  // 0x0C
    int nVersionPatch;                  // 0x10
    unsigned int nModules;              // 0x14
    FT_ModuleRec_1409E2C30* aModules[32]; // 0x18
};

struct FT_DriverRec_1409E2C30
{
    void* pClazz;                       // 0x00
    FT_LibraryRec_1409E2C30* pLibrary;  // 0x08
};

struct HinterFuncs_1409E2C30
{
    void* (*pfnGetGlobals)(FT_ModuleRec_1409E2C30* pModule);  // 0x00
};

struct FaceData_1409E2C30
{
    char pad00[0x10D8];
    HinterFuncs_1409E2C30* pHinterFuncs;  // 0x10D8
};

struct Face_1409E2C30
{
    char pad00[0x90];
    FT_DriverRec_1409E2C30* pDriver;    // 0x90
    char pad98[0x3A8 - 0x98];
    FaceData_1409E2C30* pData;          // 0x3A8
};

struct Context_1409E2C30
{
    Face_1409E2C30* pFace;              // 0x00
};

inline FT_ModuleRec_1409E2C30* FT_Get_Module_1409E2C30(FT_LibraryRec_1409E2C30* pLibrary, const char* pszName)
{
    FT_ModuleRec_1409E2C30* pResult = nullptr;
    if (pLibrary)
    {
        FT_ModuleRec_1409E2C30** ppCur = pLibrary->aModules;
        FT_ModuleRec_1409E2C30** ppLimit = ppCur + pLibrary->nModules;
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

// 0x1409E2C30
void* sub_00000001409E2C30(Context_1409E2C30* pContext)
{
    Face_1409E2C30* pFace = pContext->pFace;
    HinterFuncs_1409E2C30* pFuncs = pFace->pData->pHinterFuncs;
    FT_ModuleRec_1409E2C30* pModule = FT_Get_Module_1409E2C30(pFace->pDriver->pLibrary, "pshinter");
    if (pModule && pFuncs && pFuncs->pfnGetGlobals)
    {
        return pFuncs->pfnGetGlobals(pModule);
    }
    return nullptr;
}
