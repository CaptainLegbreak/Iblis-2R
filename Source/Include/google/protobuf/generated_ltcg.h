// What link-time code generation inlined into every generated message function: include it where a .pb.cc includes
// protobuf's own headers. IBLIS_PLAIN leaves the library's functions out of line, IBLIS_READ inlines the readers.
#pragma once
#include "D2R/Allocator.h"

// The plain operator new, which LTCG inlined into every `new` of a message.
void* operator new(size_t nSize) noexcept(false)
{
    return GetAllocator()->Allocate(nSize, 16);
}

// delete [], inlined where a repeated field frees its elements' array
void operator delete[](void* pMemory) noexcept
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

#ifndef IBLIS_CTOR
#define IBLIS_CTOR
#endif
#ifndef IBLIS_DTOR
#define IBLIS_DTOR
#endif
#ifndef IBLIS_SHCTOR
#define IBLIS_SHCTOR
#endif
#ifndef IBLIS_SHDTOR
#define IBLIS_SHDTOR
#endif
// the message helpers stay out of line unless a unit says otherwise
#ifndef IBLIS_MSG_READ
#define IBLIS_MSG_READ __declspec(noinline)
#endif
#ifndef IBLIS_MSG_TOARRAY
#define IBLIS_MSG_TOARRAY __declspec(noinline)
#endif
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#ifndef IBLIS_PLAIN
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format_ltcg.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#endif
#ifdef IBLIS_READ
#include "google/protobuf/io/coded_stream_ltcg.h"
#endif
