// Blizzard's string class (named by its type cluster, build/type_unify.json): its text, its length, its capacity
// with the top bit set while the text is in the string's own 16-byte buffer, then that buffer. Blizzard built
// protobuf with it in place of std::string (Source/Include/google/protobuf/stubs/common.h).
#pragma once
#include "D2R/Allocator.h"

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    // an empty string keeps its text in its own buffer (protobuf's mutable_x() makes one: 0x14071D830)
    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; *pData = 0; }

    const char* data() const { return pData; }
    const char* c_str() const { return pData; }
    unsigned long long size() const { return nSize; }
    unsigned long long length() const { return nSize; }
    bool empty() const { return nSize == 0; }

    // used by protobuf's inline code; their bodies are Blizzard's string library, not reproduced yet
    void clear();
    void resize(unsigned long long nSize);
    String_140035890& assign(const char* pText, unsigned long long nLength);
    String_140035890& operator=(const String_140035890& tOther);
    void swap(String_140035890& tOther);
};
