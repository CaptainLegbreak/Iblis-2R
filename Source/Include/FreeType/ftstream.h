#pragma once

#include "ftmem.h"

// FreeType FT_StreamRec
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
struct FT_StreamRec_FT
{
    unsigned char* base;                    // 0x00
    unsigned long size;                     // 0x08
    unsigned long pos;                      // 0x0C
    void* descriptor;                       // 0x10
    void* pathname;                         // 0x18
    FT_Stream_IoFunc read;                  // 0x20
    void* close;                            // 0x28
    FT_Memory memory;                       // 0x30
    unsigned char* cursor;                  // 0x38
    unsigned char* limit;                   // 0x40
};
