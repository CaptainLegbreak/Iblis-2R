extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
typedef unsigned char FT_Bool;
typedef int FT_Int;
typedef int FT_Int32;
typedef unsigned int FT_UInt;
typedef int FT_Error;

// FreeType CFF_DriverRec
struct CFF_DriverRec_FT
{
    char root[0x38];                        // 0x00 (FT_DriverRec)
    FT_UInt hinting_engine;                 // 0x38
    FT_Bool no_stem_darkening;              // 0x3C
    FT_Int darken_params[8];                // 0x40
    FT_Int32 random_seed;                   // 0x60
};
typedef CFF_DriverRec_FT* CFF_Driver;
typedef void* FT_Module;

// FreeType cff_property_set (cffdrivr.c)
// 0x00000001409D9430
FT_Error sub_00000001409D9430(FT_Module module, const char* property_name, const void* value)
{
    FT_Error error = 0;
    CFF_Driver driver = (CFF_Driver)module;

    if (!strcmp(property_name, "darkening-parameters"))
    {
        FT_Int* darken_params = (FT_Int*)value;

        FT_Int x1 = darken_params[0];
        FT_Int y1 = darken_params[1];
        FT_Int x2 = darken_params[2];
        FT_Int y2 = darken_params[3];
        FT_Int x3 = darken_params[4];
        FT_Int y3 = darken_params[5];
        FT_Int x4 = darken_params[6];
        FT_Int y4 = darken_params[7];

        if (x1 < 0 || x2 < 0 || x3 < 0 || x4 < 0 ||
            y1 < 0 || y2 < 0 || y3 < 0 || y4 < 0 ||
            x1 > x2 || x2 > x3 || x3 > x4 ||
            y1 > 500 || y2 > 500 || y3 > 500 || y4 > 500)
            return 6;

        driver->darken_params[0] = x1;
        driver->darken_params[1] = y1;
        driver->darken_params[2] = x2;
        driver->darken_params[3] = y2;
        driver->darken_params[4] = x3;
        driver->darken_params[5] = y3;
        driver->darken_params[6] = x4;
        driver->darken_params[7] = y4;

        return error;
    }
    else if (!strcmp(property_name, "hinting-engine"))
    {
        FT_UInt* hinting_engine = (FT_UInt*)value;

        if (*hinting_engine == 1)
            driver->hinting_engine = *hinting_engine;
        else
            error = 7;

        return error;
    }
    else if (!strcmp(property_name, "no-stem-darkening"))
    {
        FT_Bool* no_stem_darkening = (FT_Bool*)value;

        driver->no_stem_darkening = *no_stem_darkening;

        return error;
    }
    else if (!strcmp(property_name, "random-seed"))
    {
        FT_Int32 random_seed;

        random_seed = *(FT_Int32*)value;
        if (random_seed < 0)
            random_seed = 0;

        driver->random_seed = random_seed;

        return error;
    }

    return 0xC;
}
