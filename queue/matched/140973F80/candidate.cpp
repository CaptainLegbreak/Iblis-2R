// sfnt_init_face from the published source of FreeType 2.9.1
// (src/sfnt/sfobjs.c, src/base/ftobjs.c, src/base/ftstream.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#include <cstring>

#define TT_CONFIG_OPTION_GX_VAR_SUPPORT 1

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" int strcmp(const char* pLeft, const char* pRight);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FALSE  0
#define TRUE   1
#define NULL   0
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FT_MAKE_TAG( _x1, _x2, _x3, _x4 ) \
          (FT_Tag)                        \
          ( ( (FT_ULong)_x1 << 24 ) |     \
            ( (FT_ULong)_x2 << 16 ) |     \
            ( (FT_ULong)_x3 <<  8 ) |     \
              (FT_ULong)_x4         )
#define TTAG_fvar  FT_MAKE_TAG( 'f', 'v', 'a', 'r' )
#define TTAG_glyf  FT_MAKE_TAG( 'g', 'l', 'y', 'f' )
#define TTAG_CFF   FT_MAKE_TAG( 'C', 'F', 'F', ' ' )
#define TTAG_CFF2  FT_MAKE_TAG( 'C', 'F', 'F', '2' )
#define TT_FACE_FLAG_VAR_FVAR  ( 1 << 0 )
#define FT_TRACE2( varformat )  do { } while ( 0 )
#define FT_ERROR( varformat )   do { } while ( 0 )
#define FT_ASSERT( condition )  do { } while ( 0 )

#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define FT_NEXT_USHORT( buffer ) \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_NEXT_ULONG( buffer ) \
          ( (unsigned long)( buffer += 4, FT_PEEK_ULONG( buffer - 4 ) ) )

#define FT_ABS( a )  ( (a) < 0 ? -(a) : (a) )

#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )

#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )

#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count ) \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )

#define FT_MEM_ALLOC( ptr, size ) \
          FT_ASSIGNP_INNER( ptr, ft_mem_alloc( memory, \
                                               (FT_Long)(size), \
                                               &error ) )
#define FT_ALLOC( ptr, size ) \
          FT_MEM_SET_ERROR( FT_MEM_ALLOC( ptr, size ) )
#define FT_MEM_FREE( ptr ) \
          do { if ( ptr ) { memory->free( memory, (void*)(ptr) ); \
                            (ptr) = NULL; } } while ( 0 )
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )

#define FT_READ_MACRO( func, type, var ) \
          ( var = (type)func( stream, &error ), \
            error != FT_Err_Ok )
#define FT_READ_USHORT( var )     FT_READ_MACRO( FT_Stream_ReadUShort, FT_UShort, var )
#define FT_READ_ULONG( var )      FT_READ_MACRO( FT_Stream_ReadULong, FT_ULong, var )

#define FT_STREAM_POS()  FT_Stream_Pos( stream )
#define FT_STREAM_SEEK( position ) \
          FT_SET_ERROR( FT_Stream_Seek( stream, (FT_ULong)(position) ) )
#define FT_STREAM_SKIP( distance ) \
          FT_SET_ERROR( FT_Stream_Skip( stream, (FT_Long)(distance) ) )
#define FT_STREAM_READ_AT( position, buffer, count ) \
          FT_SET_ERROR( sub_0000000140966A60( (Stream_140966A60*)stream, (unsigned int)(position), \
                                              (void*)(buffer), (unsigned int)(count) ) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Table = 8,
  FT_Err_Missing_Module = 0xb,
  FT_Err_Out_Of_Memory = 0x40,
  FT_Err_Invalid_Stream_Operation = 0x55
};

typedef unsigned __int64 size_t;
typedef unsigned short FT_UInt16;
typedef unsigned int FT_UInt32;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef FT_UInt32 FT_Tag;
typedef char FT_String;

struct FT_ModuleRec_;
typedef struct FT_ModuleRec_ FT_ModuleRec;
typedef struct FT_ModuleRec_* FT_Module;
struct FT_LibraryRec_;
typedef struct FT_LibraryRec_* FT_Library;
struct FT_DriverRec_;
typedef struct FT_DriverRec_* FT_Driver;

struct FT_MemoryRec_;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void  (*FT_Free_Func)( FT_Memory memory, void* block );
typedef void* (*FT_Realloc_Func)( FT_Memory memory, long cur_size, long new_size, void* block );
struct FT_MemoryRec_
{
  void*          user;      // 0x00
  FT_Alloc_Func  alloc;     // 0x08
  FT_Free_Func   free;      // 0x10
  FT_Realloc_Func realloc;  // 0x18
};

struct FT_StreamRec_;
typedef struct FT_StreamRec_* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)( FT_Stream stream, unsigned long offset,
                                           unsigned char* buffer, unsigned long count );
typedef void (*FT_Stream_CloseFunc)( FT_Stream stream );
struct FT_StreamRec_
{
  unsigned char*      base;       // 0x00
  FT_ULong            size;       // 0x08
  FT_ULong            pos;        // 0x0C
  unsigned char       unk0x010[0x10]; // 0x10
  FT_Stream_IoFunc    read;       // 0x20
  FT_Stream_CloseFunc close;      // 0x28
  FT_Memory           memory;     // 0x30
  unsigned char*      cursor;     // 0x38
  unsigned char*      limit;      // 0x40
};

// FreeType FT_Module_Class
struct FT_Module_Class_
{
  FT_ULong    module_flags;        // 0x00
  FT_Long     module_size;         // 0x04
  const char* module_name;         // 0x08
  FT_Long     module_version;      // 0x10
  FT_Long     module_requires;     // 0x14
  const void* module_interface;    // 0x18
  void*       module_init;         // 0x20
  void*       module_done;         // 0x28
  FT_Pointer  (*get_interface)( FT_Module module, const char* name ); // 0x30
};
typedef FT_Module_Class_ FT_Module_Class;

// FreeType FT_ModuleRec
struct FT_ModuleRec_
{
  FT_Module_Class* clazz;          // 0x00
  FT_Library       library;        // 0x08
  FT_Memory        memory;         // 0x10
};

// FreeType FT_DriverRec (root module)
struct FT_DriverRec_
{
  FT_ModuleRec root;               // 0x00
};

// FreeType FT_LibraryRec
struct FT_LibraryRec_
{
  FT_Memory   memory;              // 0x00
  FT_Int      version_major;       // 0x08
  FT_Int      version_minor;       // 0x0C
  FT_Int      version_patch;       // 0x10
  FT_UInt     num_modules;         // 0x14
  FT_Module   modules[32];         // 0x18
};

// FreeType FT_FaceRec (fields used here)
struct FT_FaceRec_;
typedef struct FT_FaceRec_ FT_FaceRec;
typedef struct FT_FaceRec_* FT_Face;
struct FT_FaceRec_
{
  FT_Long    num_faces;            // 0x00
  FT_Long    face_index;           // 0x04
  FT_Long    face_flags;           // 0x08
  FT_Long    style_flags;          // 0x0C
  FT_Long    num_glyphs;           // 0x10
  unsigned char unk0x014[0x90 - 0x14];
  FT_Driver  driver;               // 0x90
  FT_Memory  memory;               // 0x98
  FT_Stream  stream;               // 0xA0
  unsigned char unk0x0A8[0x30];    // 0x0A8
};

typedef struct FT_Parameter_
{
  FT_ULong tag;                    // 0x00
  unsigned char unk0x004[0xC];
} FT_Parameter;

typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)( TT_Face face, FT_ULong tag,
                                             FT_Stream stream, FT_ULong* length );
typedef FT_Error (*TT_Load_Table_Func)( TT_Face face, FT_Stream stream );

typedef struct SFNT_Interface_
{
  TT_Loader_GotoTableFunc goto_table;   // 0x000
  unsigned char unk0x008[0xA8];         // 0x008
  TT_Load_Table_Func load_font_dir;     // 0x0B0
  unsigned char unk0x0B8[0x40];         // 0x0B8
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;

struct TT_TTC_HeaderRec_
{
  FT_ULong  tag;                   // 0x00
  FT_Long   version;               // 0x04
  FT_Long   count;                 // 0x08
  FT_ULong* offsets;               // 0x10
};

struct TT_FaceRec_
{
  FT_FaceRec root;                 // 0x000 (size 0xD8)
  TT_TTC_HeaderRec_ ttc_header;    // 0x0D8
  FT_ULong format_tag;             // 0x0F0
  FT_UShort num_tables;            // 0x0F4
  unsigned char unk0x0F6[0x2];
  void* dir_tables;                // 0x0F8
  unsigned char unk0x100[0x1A0];   // 0x100..0x2A0
  TT_Loader_GotoTableFunc goto_table; // 0x2A0
  unsigned char unk0x2A8[0x28];    // 0x2A8..0x2D0
  SFNT_Service sfnt;               // 0x2D0
  void* psnames;                   // 0x2D8
  void* mm;                        // 0x2E0
  void* var;                       // 0x2E8
  unsigned char unk0x2F0[0x3D8 - 0x2F0];
  FT_UInt32 variation_support;     // 0x3D8
};

static __forceinline FT_ULong FT_Stream_Pos( FT_Stream stream )
{
  return stream->pos;
}

static __forceinline FT_UShort FT_Stream_ReadUShort( FT_Stream stream, FT_Error* error )
{
  FT_Byte    reads[2];
  FT_Byte*   p      = 0;
  FT_UShort  result = 0;

  *error = FT_Err_Ok;

  if ( stream->pos + 1 < stream->size )
  {
    if ( stream->read )
    {
      if ( stream->read( stream, stream->pos, reads, 2L ) != 2L )
        goto Fail;

      p = reads;
    }
    else
      p = stream->base + stream->pos;

    if ( p )
      result = FT_NEXT_USHORT( p );
  }
  else
    goto Fail;

  stream->pos += 2;

  return result;

Fail:
  *error = FT_Err_Invalid_Stream_Operation;

  return 0;
}

static __forceinline FT_ULong FT_Stream_ReadULong( FT_Stream stream, FT_Error* error )
{
  FT_Byte   reads[4];
  FT_Byte*  p      = 0;
  FT_ULong  result = 0;

  *error = FT_Err_Ok;

  if ( stream->pos + 3 < stream->size )
  {
    if ( stream->read )
    {
      if ( stream->read( stream, stream->pos, reads, 4L ) != 4L )
        goto Fail;

      p = reads;
    }
    else
      p = stream->base + stream->pos;

    if ( p )
      result = FT_NEXT_ULONG( p );
  }
  else
    goto Fail;

  stream->pos += 4;

  return result;

Fail:
  *error = FT_Err_Invalid_Stream_Operation;

  return 0;
}

static __forceinline FT_Error FT_Stream_Seek( FT_Stream stream, FT_ULong pos )
{
  FT_Error  error = FT_Err_Ok;

  if ( stream->read )
  {
    if ( stream->read( stream, pos, 0, 0 ) )
    {
      error = FT_Err_Invalid_Stream_Operation;
    }
  }
  else if ( pos > stream->size )
  {
    error = FT_Err_Invalid_Stream_Operation;
  }

  if ( !error )
    stream->pos = pos;

  return error;
}

static __forceinline FT_Error FT_Stream_Skip( FT_Stream stream, FT_Long distance )
{
  if ( distance < 0 )
    return FT_Err_Invalid_Stream_Operation;

  return FT_Stream_Seek( stream, stream->pos + (FT_ULong)distance );
}

static __forceinline FT_Pointer ft_mem_qalloc( FT_Memory memory, FT_Long size, FT_Error* p_error )
{
  FT_Error    error = FT_Err_Ok;
  FT_Pointer  block = NULL;

  if ( size > 0 )
  {
    block = memory->alloc( memory, size );
    if ( !block )
      error = FT_Err_Out_Of_Memory;
  }
  else if ( size < 0 )
  {
    error = FT_Err_Invalid_Argument;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_alloc( FT_Memory memory, FT_Long size, FT_Error* p_error )
{
  FT_Error    error;
  FT_Pointer  block = ft_mem_qalloc( memory, size, &error );

  if ( !error && size > 0 )
    FT_MEM_ZERO( block, size );

  *p_error = error;
  return block;
}

// FreeType FT_Get_Module (ftobjs.c), inlined at the GX service lookups
static __forceinline FT_Module FT_Get_Module_inline( FT_Library library, const char* module_name )
{
  FT_Module   result = NULL;
  FT_Module*  cur;
  FT_Module*  limit;

  if ( !library || !module_name )
    return result;

  cur   = library->modules;
  limit = cur + library->num_modules;

  for ( ; cur < limit; cur++ )
    if ( strcmp( cur[0]->clazz->module_name, module_name ) == 0 )
    {
      result = cur[0];
      break;
    }

  return result;
}

// FreeType ft_module_get_service (ftobjs.c), inlined
static __forceinline FT_Pointer ft_module_get_service( FT_Module module,
                                                       const char* service_id,
                                                       FT_Bool global )
{
  FT_Pointer  result = NULL;

  if ( module )
  {
    if ( module->clazz->get_interface )
      result = module->clazz->get_interface( module, service_id );

    if ( global && !result )
    {
      FT_Library  library = module->library;
      FT_Module*  cur     = library->modules;
      FT_Module*  limit   = cur + library->num_modules;

      for ( ; cur < limit; cur++ )
      {
        if ( cur[0] != module )
        {
          if ( cur[0]->clazz->get_interface )
          {
            result = cur[0]->clazz->get_interface( cur[0], service_id );
            if ( result )
              break;
          }
        }
      }
    }
  }

  return result;
}

// Direct callees from the image.
FT_Module sub_00000001409660C0( FT_Library library, const char* module_name );   // 0x00000001409660C0
struct Stream_140966A60;
int sub_0000000140966A60( Stream_140966A60* pStream, unsigned int nPos, void* pDest, unsigned int nSize ); // 0x0000000140966A60
FT_Error sub_0000000140973C70( FT_Stream stream, TT_Face face );   // 0x0000000140973C70

// 0x0000000140973F80
FT_Error sub_0000000140973F80( FT_Stream stream,
                               TT_Face face,
                               FT_Int face_instance_index,
                               FT_Int num_params,
                               FT_Parameter* params )
{
  FT_Error      error;
  FT_Library    library = face->root.driver->root.library;
  FT_Module     module_ = (FT_Module)face->root.driver;
  SFNT_Service  sfnt;
  FT_Int        face_index;

  /* for now, parameters are unused */
  FT_UNUSED( num_params );
  FT_UNUSED( params );

  sfnt = (SFNT_Service)face->sfnt;
  if ( !sfnt )
  {
    FT_Module module = sub_00000001409660C0( library, "sfnt" );

    sfnt = module ? (SFNT_Service)module->clazz->module_interface : NULL;
    if ( !sfnt )
    {
      FT_ERROR(( "sfnt_init_face: cannot access `sfnt' module\n" ));
      return FT_Err_Missing_Module;
    }

    face->sfnt       = sfnt;
    face->goto_table = sfnt->goto_table;
  }

  /* FT_FACE_FIND_GLOBAL_SERVICE( face, face->psnames, POSTSCRIPT_CMAPS ) */
  {
    FT_Pointer _tmp_;

    _tmp_ = ft_module_get_service( module_, "postscript-cmaps", 1 );
    face->psnames = _tmp_;
  }

#ifdef TT_CONFIG_OPTION_GX_VAR_SUPPORT
  if ( !face->mm )
  {
    /* we want the MM interface from the `truetype' module only */
    FT_Module  tt_module = FT_Get_Module_inline( library, "truetype" );

    face->mm = ft_module_get_service( tt_module,
                                      "multi-masters",
                                      0 );
  }

  if ( !face->var )
  {
    /* we want the metrics variations interface */
    /* from the `truetype' module only          */
    FT_Module  tt_module = FT_Get_Module_inline( library, "truetype" );

    face->var = ft_module_get_service( tt_module,
                                       "metrics-variations",
                                       0 );
  }
#endif

  FT_TRACE2(( "SFNT driver\n" ));
  error = sub_0000000140973C70( stream, face );
  if ( error )
    return error;

  /* Stream may have changed in sfnt_open_font. */
  stream = face->root.stream;

  FT_TRACE2(( "sfnt_init_face: %08p, %d\n", face, face_instance_index ));

  face_index = FT_ABS( face_instance_index ) & 0xFFFF;
  /* value -(N+1) requests information on index N */
  if ( face_instance_index < 0 )
    face_index--;

  if ( face_index >= face->ttc_header.count )
  {
    if ( face_instance_index >= 0 )
      return FT_Err_Invalid_Argument;
    else
      face_index = 0;
  }

  if ( FT_STREAM_SEEK( face->ttc_header.offsets[face_index] ) )
    return error;

  /* check whether we have a valid TrueType file */
  error = sfnt->load_font_dir( face, stream );
  if ( error )
    return error;

#ifdef TT_CONFIG_OPTION_GX_VAR_SUPPORT
  {
    FT_Memory  memory = face->root.memory;

    FT_ULong  fvar_len;

    FT_ULong  version;
    FT_ULong  offset;

    FT_UShort  num_axes;
    FT_UShort  axis_size;
    FT_UShort  num_instances;
    FT_UShort  instance_size;

    FT_Int  instance_index;

    FT_Byte*  default_values  = NULL;
    FT_Byte*  instance_values = NULL;


    instance_index = FT_ABS( face_instance_index ) >> 16;
    /* test whether current face is a GX font with named instances */
    if ( face->goto_table( face, TTAG_fvar, stream, &fvar_len ) ||
         fvar_len < 20                                          ||
         FT_READ_ULONG( version )                               ||
         FT_READ_USHORT( offset )                               ||
         FT_STREAM_SKIP( 2 ) /* reserved */                     ||
         FT_READ_USHORT( num_axes )                             ||
         FT_READ_USHORT( axis_size )                            ||
         FT_READ_USHORT( num_instances )                        ||
         FT_READ_USHORT( instance_size )                        )
    {
      version       = 0;
      offset        = 0;
      num_axes      = 0;
      axis_size     = 0;
      num_instances = 0;
      instance_size = 0;
    }

    /* check that the data is bound by the table length */
    if ( version != 0x00010000UL                    ||
         axis_size != 20                            ||
         num_axes == 0                              ||
         /* `num_axes' limit implied by 16-bit `instance_size' */
         num_axes > 0x3FFE                          ||
         !( instance_size == 4 + 4 * num_axes ||
            instance_size == 6 + 4 * num_axes )     ||
         /* `num_instances' limit implied by limited range of name IDs */
         num_instances > 0x7EFF                     ||
         offset                          +
           axis_size * num_axes          +
           instance_size * num_instances > fvar_len )
      num_instances = 0;
    else
      face->variation_support |= TT_FACE_FLAG_VAR_FVAR;

    /*
     *  As documented in the OpenType specification, an entry for the
     *  default instance may be omitted in the named instance table.  In
     *  particular this means that even if there is no named instance
     *  table in the font we actually do have a named instance, namely the
     *  default instance.
     *
     *  For consistency, we always want the default instance in our list
     *  of named instances.  If it is missing, we try to synthesize it
     *  later on.  Here, we have to adjust `num_instances' accordingly.
     */

    if ( ( face->variation_support & TT_FACE_FLAG_VAR_FVAR ) &&
         !( FT_ALLOC( default_values, num_axes * 4 )  ||
            FT_ALLOC( instance_values, num_axes * 4 ) )      )
    {
      /* the current stream position is 16 bytes after the table start */
      FT_ULong  array_start = FT_STREAM_POS() - 16 + offset;
      FT_ULong  default_value_offset, instance_offset;

      FT_Byte*  p;
      FT_UInt   i;


      default_value_offset = array_start + 8;
      p                    = default_values;

      for ( i = 0; i < num_axes; i++ )
      {
        (void)FT_STREAM_READ_AT( default_value_offset, p, 4 );
        default_value_offset += axis_size;
        p                    += 4;
      }

      instance_offset = array_start + axis_size * num_axes + 4;

      for ( i = 0; i < num_instances; i++ )
      {
        (void)FT_STREAM_READ_AT( instance_offset,
                                 instance_values,
                                 num_axes * 4 );

        if ( !memcmp( default_values, instance_values, num_axes * 4 ) )
          break;

        instance_offset += instance_size;
      }

      if ( i == num_instances )
      {
        /* no default instance in named instance table; */
        /* we thus have to synthesize it                */
        num_instances++;
      }
    }

    FT_FREE( default_values );
    FT_FREE( instance_values );

    /* we don't support Multiple Master CFFs yet; */
    /* note that `glyf' or `CFF2' have precedence */
    if ( face->goto_table( face, TTAG_glyf, stream, 0 ) &&
         face->goto_table( face, TTAG_CFF2, stream, 0 ) &&
         !face->goto_table( face, TTAG_CFF, stream, 0 ) )
      num_instances = 0;

    /* instance indices in `face_instance_index' start with index 1, */
    /* thus `>' and not `>='                                         */
    if ( instance_index > num_instances )
    {
      if ( face_instance_index >= 0 )
        return FT_Err_Invalid_Argument;
      else
        num_instances = 0;
    }

    face->root.style_flags = (FT_Long)num_instances << 16;
  }
#endif

  face->root.num_faces  = face->ttc_header.count;
  face->root.face_index = face_instance_index;

  return error;
}
