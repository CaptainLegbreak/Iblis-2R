typedef unsigned char FT_Bool;
typedef int FT_Int;
typedef int FT_Int32;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef int FT_Error;
typedef unsigned long long FT_Offset;
struct FT_MemoryRec_;
typedef FT_MemoryRec_* FT_Memory;

// FreeType FT_ModuleRec (ftobjs.h)
struct FT_ModuleRec_FT
{
    void* clazz;                            // 0x00
    void* library;                          // 0x08
    FT_Memory memory;                       // 0x10
};
typedef FT_ModuleRec_FT* FT_Module;

// FreeType PS_DriverRec (psaux.h)
struct PS_DriverRec_FT
{
    char root[0x38];                        // 0x00 FT_DriverRec
    FT_UInt hinting_engine;                 // 0x38
    FT_Bool no_stem_darkening;              // 0x3C
    FT_Int darken_params[8];                // 0x40
    FT_Int32 random_seed;                   // 0x60
};
typedef PS_DriverRec_FT* PS_Driver;

// FreeType cff_driver_init (cffobjs.c)
// 0x00000001409E47E0
FT_Error sub_00000001409E47E0(FT_Module module)
{
    PS_Driver driver = (PS_Driver)module;

    FT_UInt32 seed;

    /* set default property values, cf. `ftcff.h' */
    driver->hinting_engine = 1; /* FT_HINTING_ADOBE */

    driver->no_stem_darkening = 1;

    driver->darken_params[0] = 500;
    driver->darken_params[1] = 400;
    driver->darken_params[2] = 1000;
    driver->darken_params[3] = 275;
    driver->darken_params[4] = 1667;
    driver->darken_params[5] = 275;
    driver->darken_params[6] = 2333;
    driver->darken_params[7] = 0;

    /* compute random seed from some memory addresses */
    seed = (FT_UInt32)((FT_Offset)(char*)&seed ^
                       (FT_Offset)(char*)&module ^
                       (FT_Offset)(char*)module->memory);
    seed = seed ^ (seed >> 10) ^ (seed >> 20);

    driver->random_seed = (FT_Int32)seed;
    if (driver->random_seed < 0)
        driver->random_seed = -driver->random_seed;
    else if (driver->random_seed == 0)
        driver->random_seed = 123456789;

    return 0;
}
