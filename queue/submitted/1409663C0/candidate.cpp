// iblis: lang:c
// src/base/ftbase.c of FreeType 2.9.1 (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and contributors), preprocessed and cut to what the function needs.
#define _CRT_SECURE_NO_WARNINGS
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>

typedef signed long FT_Pos;
typedef struct FT_Vector_
  {
    FT_Pos x;
    FT_Pos y;
  } FT_Vector;
typedef struct FT_Outline_
  {
    short n_contours;
    short n_points;
    FT_Vector* points;
    char* tags;
    short* contours;
    int flags;
  } FT_Outline;
typedef int
  (*FT_Outline_MoveToFunc)( const FT_Vector* to,
                            void* user );
typedef int
  (*FT_Outline_LineToFunc)( const FT_Vector* to,
                            void* user );
typedef int
  (*FT_Outline_ConicToFunc)( const FT_Vector* control,
                             const FT_Vector* to,
                             void* user );
typedef int
  (*FT_Outline_CubicToFunc)( const FT_Vector* control1,
                             const FT_Vector* control2,
                             const FT_Vector* to,
                             void* user );
typedef struct FT_Outline_Funcs_
  {
    FT_Outline_MoveToFunc move_to;
    FT_Outline_LineToFunc line_to;
    FT_Outline_ConicToFunc conic_to;
    FT_Outline_CubicToFunc cubic_to;
    int shift;
    FT_Pos delta;
  } FT_Outline_Funcs;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef int FT_Error;
enum
{
    FT_Err_Invalid_Argument = 0x06 + 0,
    FT_Err_Invalid_Outline = 0x14 + 0,
    FT_Err_Ok = 0x00,
};

// The link knew the only table of functions this is called with (ftgrays.c's, with shift 0 and delta 0), so the calls are direct.
int sub_0000000140967A70(const FT_Vector* to, void* user);   // 0x0000000140967A70
// iblis: differs this is the library's own prototype
int sub_0000000140967AC0(const FT_Vector* to, void* user);   // 0x0000000140967AC0
// iblis: differs this is the library's own prototype
int sub_0000000140967AF0(const FT_Vector* control, const FT_Vector* to, void* user);   // 0x0000000140967AF0
// iblis: differs this is the library's own prototype
int sub_0000000140967B10(const FT_Vector* control1, const FT_Vector* control2, const FT_Vector* to, void* user);   // 0x0000000140967B10
// iblis: differs this is the library's own prototype
static const FT_Outline_Funcs g_tGrayFuncs = { sub_0000000140967A70, sub_0000000140967AC0, sub_0000000140967AF0, sub_0000000140967B10, 0, 0 };

// 0x00000001409663C0
FT_Error sub_00000001409663C0( FT_Outline* outline, const FT_Outline_Funcs* unused, void* user ) {
    // non-original: the parameter that the link replaced by the table keeps its first store
    void* pUnused = (void*)unused;
    (void)pUnused;
    const FT_Outline_Funcs* const func_interface = &g_tGrayFuncs;
    FT_Vector v_last;
    FT_Vector v_control;
    FT_Vector v_start;
    FT_Vector* point;
    FT_Vector* limit;
    char* tags;
    FT_Error error;
    FT_Int n;
    FT_UInt first;
    FT_Int tag;
    FT_Int shift;
    FT_Pos delta;
    if ( !outline )
      return FT_Err_Invalid_Outline;
    if ( !func_interface )
      return FT_Err_Invalid_Argument;
    shift = func_interface->shift;
    delta = func_interface->delta;
    first = 0;
    for ( n = 0; n < outline->n_contours; n++ )
    {
      FT_Int last;
      do { } while ( 0 );
      last = outline->contours[n];
      if ( last < 0 )
        goto Invalid_Outline;
      limit = outline->points + last;
      v_start = outline->points[first];
      v_start.x = ( ( (v_start.x) < 0 ? -( -(v_start.x) << shift ) : ( (v_start.x) << shift ) ) - delta );
      v_start.y = ( ( (v_start.y) < 0 ? -( -(v_start.y) << shift ) : ( (v_start.y) << shift ) ) - delta );
      v_last = outline->points[last];
      v_last.x = ( ( (v_last.x) < 0 ? -( -(v_last.x) << shift ) : ( (v_last.x) << shift ) ) - delta );
      v_last.y = ( ( (v_last.y) < 0 ? -( -(v_last.y) << shift ) : ( (v_last.y) << shift ) ) - delta );
      v_control = v_start;
      point = outline->points + first;
      tags = outline->tags + first;
      tag = ( tags[0] & 3 );
      if ( tag == 2 )
        goto Invalid_Outline;
      if ( tag == 0 )
      {
        if ( ( outline->tags[last] & 3 ) == 1 )
        {
          v_start = v_last;
          limit--;
        }
        else
        {
          v_start.x = ( v_start.x + v_last.x ) / 2;
          v_start.y = ( v_start.y + v_last.y ) / 2;
        }
        point--;
        tags--;
      }
      do { } while ( 0 );
      error = func_interface->move_to( &v_start, user );
      if ( error )
        goto Exit;
      while ( point < limit )
      {
        point++;
        tags++;
        tag = ( tags[0] & 3 );
        switch ( tag )
        {
        case 1:
          {
            FT_Vector vec;
            vec.x = ( ( (point->x) < 0 ? -( -(point->x) << shift ) : ( (point->x) << shift ) ) - delta );
            vec.y = ( ( (point->y) < 0 ? -( -(point->y) << shift ) : ( (point->y) << shift ) ) - delta );
            do { } while ( 0 );
            error = func_interface->line_to( &vec, user );
            if ( error )
              goto Exit;
            continue;
          }
        case 0:
          v_control.x = ( ( (point->x) < 0 ? -( -(point->x) << shift ) : ( (point->x) << shift ) ) - delta );
          v_control.y = ( ( (point->y) < 0 ? -( -(point->y) << shift ) : ( (point->y) << shift ) ) - delta );
        Do_Conic:
          if ( point < limit )
          {
            FT_Vector vec;
            FT_Vector v_middle;
            point++;
            tags++;
            tag = ( tags[0] & 3 );
            vec.x = ( ( (point->x) < 0 ? -( -(point->x) << shift ) : ( (point->x) << shift ) ) - delta );
            vec.y = ( ( (point->y) < 0 ? -( -(point->y) << shift ) : ( (point->y) << shift ) ) - delta );
            if ( tag == 1 )
            {
              do { } while ( 0 );
              error = func_interface->conic_to( &v_control, &vec, user );
              if ( error )
                goto Exit;
              continue;
            }
            if ( tag != 0 )
              goto Invalid_Outline;
            v_middle.x = ( v_control.x + vec.x ) / 2;
            v_middle.y = ( v_control.y + vec.y ) / 2;
            do { } while ( 0 );
            error = func_interface->conic_to( &v_control, &v_middle, user );
            if ( error )
              goto Exit;
            v_control = vec;
            goto Do_Conic;
          }
          do { } while ( 0 );
          error = func_interface->conic_to( &v_control, &v_start, user );
          goto Close;
        default:
          {
            FT_Vector vec1, vec2;
            if ( point + 1 > limit ||
                 ( tags[1] & 3 ) != 2 )
              goto Invalid_Outline;
            point += 2;
            tags += 2;
            vec1.x = ( ( (point[-2].x) < 0 ? -( -(point[-2].x) << shift ) : ( (point[-2].x) << shift ) ) - delta );
            vec1.y = ( ( (point[-2].y) < 0 ? -( -(point[-2].y) << shift ) : ( (point[-2].y) << shift ) ) - delta );
            vec2.x = ( ( (point[-1].x) < 0 ? -( -(point[-1].x) << shift ) : ( (point[-1].x) << shift ) ) - delta );
            vec2.y = ( ( (point[-1].y) < 0 ? -( -(point[-1].y) << shift ) : ( (point[-1].y) << shift ) ) - delta );
            if ( point <= limit )
            {
              FT_Vector vec;
              vec.x = ( ( (point->x) < 0 ? -( -(point->x) << shift ) : ( (point->x) << shift ) ) - delta );
              vec.y = ( ( (point->y) < 0 ? -( -(point->y) << shift ) : ( (point->y) << shift ) ) - delta );
              do { } while ( 0 );
              error = func_interface->cubic_to( &vec1, &vec2, &vec, user );
              if ( error )
                goto Exit;
              continue;
            }
            do { } while ( 0 );
            error = func_interface->cubic_to( &vec1, &vec2, &v_start, user );
            goto Close;
          }
        }
      }
      do { } while ( 0 );
      error = func_interface->line_to( &v_start, user );
    Close:
      if ( error )
        goto Exit;
      first = (FT_UInt)last + 1;
    }
    do { } while ( 0 );
    return FT_Err_Ok;
  Invalid_Outline:
    error = FT_Err_Invalid_Outline;
  Exit:
    do { } while ( 0 );
    return error;
  }
