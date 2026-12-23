// Blizzard's string class (named by its type cluster, build/type_unify.json): its text, its length, its capacity
// with the top bit set while the text is in the string's own 16-byte buffer, then that buffer. Blizzard built
// protobuf with it in place of std::string (Source/Include/google/protobuf/stubs/common.h).
#pragma once
#include <string.h>
#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};                 // the name the verified units give the interface here
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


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
#ifdef IBLIS_GENERATED
    void clear() { pData[0] = 0; nSize = 0; }
#else
    void clear();
#endif
    void reserve(unsigned long long nLength);   // 0x000000014005CEC0
    void resize(unsigned long long nSize);
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& assign(const char* pText) { return assign(pText, strlen(pText)); }
    String_140035890& assign(const String_140035890& t) { return *this = t; }
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    // 0x14005CDA0 is this constructor without the pointer it returns: LTCG dropped what no caller reads
    String_140035890(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String_140035890(const char* pText) : String_140035890(pText, strlen(pText)) {}
    ~String_140035890() { if ((long long)nCapacity >= 0) { char* pText = pData; sub_0000000140BB4BD0()->Free(pText); } }
    String_140035890& operator=(const String_140035890& tOther);
    void swap(String_140035890& tOther);
};
