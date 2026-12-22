// FT_Get_Module from the published source of FreeType 2.9.1 (src/base/ftobjs.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" int strcmp(const char* szLeft, const char* szRight);

#define NULL  0
#define ft_strcmp   strcmp

typedef char FT_String;
typedef unsigned int FT_UInt;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_ModuleRec_* FT_Module;
typedef struct FT_Module_Class_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  const FT_String* module_name;  /* 0x008 */
  unsigned char  unk0x010[0x28]; /* 0x010 */
} FT_Module_Class;
typedef struct FT_ModuleRec_
{
  FT_Module_Class* clazz;        /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
} FT_ModuleRec;
typedef struct FT_LibraryRec_
{
  unsigned char  unk0x000[0x14]; /* 0x000 */
  FT_UInt num_modules;           /* 0x014 */
  FT_Module modules[32];         /* 0x018 */
  unsigned char  unk0x118[0x48]; /* 0x118 */
} FT_LibraryRec;

// 0x00000001409D8CD0
FT_Module sub_00000001409D8CD0(FT_Library library, const char* module_name)
{
  FT_Module   result = NULL;
  FT_Module*  cur;
  FT_Module*  limit;

  if ( !library || !module_name )
    return result;

  cur   = library->modules;
  limit = cur + library->num_modules;

  for ( ; cur < limit; cur++ )
    if ( ft_strcmp( cur[0]->clazz->module_name, module_name ) == 0 )
    {
      result = cur[0];
      break;
    }

  return result;
}
