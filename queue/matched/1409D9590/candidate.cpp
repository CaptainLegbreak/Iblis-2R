extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
typedef unsigned char FT_Bool;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef int FT_Error;

// FreeType CFF_DriverRec
struct CFF_DriverRec_FT
{
    char root[0x38];                        // 0x00 (FT_DriverRec)
    FT_UInt hinting_engine;                 // 0x38
    FT_Bool no_stem_darkening;              // 0x3C
    FT_Int darken_params[8];                // 0x40
};
typedef CFF_DriverRec_FT* CFF_Driver;
typedef void* FT_Module;

// FreeType cff_property_get (cffdrivr.c)
// 0x00000001409D9590
FT_Error sub_00000001409D9590(FT_Module module, const char* property_name, const void* value)
{
    FT_Error error = 0;
    CFF_Driver driver = (CFF_Driver)module;

    if (!strcmp(property_name, "darkening-parameters"))
    {
        FT_Int* darken_params = driver->darken_params;
        FT_Int* val = (FT_Int*)value;

        val[0] = darken_params[0];
        val[1] = darken_params[1];
        val[2] = darken_params[2];
        val[3] = darken_params[3];
        val[4] = darken_params[4];
        val[5] = darken_params[5];
        val[6] = darken_params[6];
        val[7] = darken_params[7];

        return error;
    }
    else if (!strcmp(property_name, "hinting-engine"))
    {
        FT_UInt hinting_engine = driver->hinting_engine;
        FT_UInt* val = (FT_UInt*)value;

        *val = hinting_engine;

        return error;
    }
    else if (!strcmp(property_name, "no-stem-darkening"))
    {
        FT_Bool no_stem_darkening = driver->no_stem_darkening;
        FT_Bool* val = (FT_Bool*)value;

        *val = no_stem_darkening;

        return error;
    }

    return 0xC;
}
