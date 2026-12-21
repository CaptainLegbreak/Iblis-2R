#pragma once

typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef long FT_Long;
typedef int FT_Error;

#define FT_BYTE_(p, i) (((const FT_Byte*)(p))[(i)])
#define FT_BYTE_U16(p, i, s) ((unsigned short)(FT_BYTE_(p, i)) << (s))
#define FT_BYTE_U32(p, i, s) ((FT_UInt32)(FT_BYTE_(p, i)) << (s))
typedef int FT_Int;

#define FT_PEEK_USHORT(p) ((unsigned short)(FT_BYTE_U16(p, 0, 8) | FT_BYTE_U16(p, 1, 0)))
#define FT_PEEK_ULONG(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 24) | FT_BYTE_U32(p, 1, 16) | FT_BYTE_U32(p, 2, 8) | FT_BYTE_U32(p, 3, 0)))
#define FT_NEXT_ULONG(buffer) ((unsigned long)(buffer += 4, FT_PEEK_ULONG(buffer - 4)))
#define FT_PEEK_UOFF3(p) ((FT_UInt32)(FT_BYTE_U32(p, 0, 16) | FT_BYTE_U32(p, 1, 8) | FT_BYTE_U32(p, 2, 0)))
#define FT_NEXT_UOFF3(buffer) ((unsigned long)(buffer += 3, FT_PEEK_UOFF3(buffer - 3)))
#define FT_NEXT_BYTE(buffer) ((unsigned char)*buffer++)
#define TT_PEEK_ULONG FT_PEEK_ULONG
#define TT_PEEK_USHORT FT_PEEK_USHORT
#define TT_NEXT_UINT24 FT_NEXT_UOFF3
