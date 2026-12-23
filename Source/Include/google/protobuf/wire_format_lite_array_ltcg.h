// What the generated SerializeWithCachedSizesToArray functions call, from protobuf v2.6.1's io/coded_stream.cc and
// wire_format_lite_inl.h (BSD-3-Clause, Google Inc.). This image keeps one copy of each out of line, and link-time code
// generation knew which registers it leaves alone, which the compiler knows only of a function with internal linkage:
// each is a function of an unnamed namespace with its address (as in wire_format_ltcg.h) and is compared with the image.
#pragma once
#include <cstring>
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
namespace io {
namespace {

// CodedOutputStream::WriteVarint32FallbackToArray.
// 0x0000000140A6B9B0
__declspec(noinline) uint8* CodedOutputStream_WriteVarint32FallbackToArray(uint32 value, uint8* target) {
  target[0] = static_cast<uint8>(value | 0x80);
  if (value >= (1 << 7)) {
    target[1] = static_cast<uint8>((value >>  7) | 0x80);
    if (value >= (1 << 14)) {
      target[2] = static_cast<uint8>((value >> 14) | 0x80);
      if (value >= (1 << 21)) {
        target[3] = static_cast<uint8>((value >> 21) | 0x80);
        if (value >= (1 << 28)) {
          target[4] = static_cast<uint8>(value >> 28);
          return target + 5;
        } else {
          target[3] &= 0x7F;
          return target + 4;
        }
      } else {
        target[2] &= 0x7F;
        return target + 3;
      }
    } else {
      target[1] &= 0x7F;
      return target + 2;
    }
  } else {
    target[0] &= 0x7F;
    return target + 1;
  }
}

// CodedOutputStream::WriteVarint64ToArray.
// 0x0000000140A6BAE0
__declspec(noinline) uint8* CodedOutputStream_WriteVarint64ToArray(uint64 value, uint8* target) {
  // Splitting into 32-bit pieces gives better performance on 32-bit
  // processors.
  uint32 part0 = static_cast<uint32>(value      );
  uint32 part1 = static_cast<uint32>(value >> 28);
  uint32 part2 = static_cast<uint32>(value >> 56);

  int size;

  // Here we can't really optimize for small numbers, since the value is
  // split into three parts.  Cheking for numbers < 128, for instance,
  // would require three comparisons, since you'd have to make sure part1
  // and part2 are zero.  However, if the caller is using 64-bit integers,
  // it is likely that they expect the numbers to often be very large, so
  // we probably don't want to optimize for small numbers anyway.  Thus,
  // we end up with a hardcoded binary search tree...
  if (part2 == 0) {
    if (part1 == 0) {
      if (part0 < (1 << 14)) {
        if (part0 < (1 << 7)) {
          size = 1; goto size1;
        } else {
          size = 2; goto size2;
        }
      } else {
        if (part0 < (1 << 21)) {
          size = 3; goto size3;
        } else {
          size = 4; goto size4;
        }
      }
    } else {
      if (part1 < (1 << 14)) {
        if (part1 < (1 << 7)) {
          size = 5; goto size5;
        } else {
          size = 6; goto size6;
        }
      } else {
        if (part1 < (1 << 21)) {
          size = 7; goto size7;
        } else {
          size = 8; goto size8;
        }
      }
    }
  } else {
    if (part2 < (1 << 7)) {
      size = 9; goto size9;
    } else {
      size = 10; goto size10;
    }
  }

  size10: target[9] = static_cast<uint8>((part2 >>  7) | 0x80);
  size9 : target[8] = static_cast<uint8>((part2      ) | 0x80);
  size8 : target[7] = static_cast<uint8>((part1 >> 21) | 0x80);
  size7 : target[6] = static_cast<uint8>((part1 >> 14) | 0x80);
  size6 : target[5] = static_cast<uint8>((part1 >>  7) | 0x80);
  size5 : target[4] = static_cast<uint8>((part1      ) | 0x80);
  size4 : target[3] = static_cast<uint8>((part0 >> 21) | 0x80);
  size3 : target[2] = static_cast<uint8>((part0 >> 14) | 0x80);
  size2 : target[1] = static_cast<uint8>((part0 >>  7) | 0x80);
  size1 : target[0] = static_cast<uint8>((part0      ) | 0x80);

  target[size-1] &= 0x7F;
  return target + size;
}

}  // namespace

inline uint8* CodedOutputStream::WriteVarint32FallbackToArray(uint32 value, uint8* target) {
  return CodedOutputStream_WriteVarint32FallbackToArray(value, target);
}

inline uint8* CodedOutputStream::WriteVarint64ToArray(uint64 value, uint8* target) {
  return CodedOutputStream_WriteVarint64ToArray(value, target);
}

inline uint8* CodedOutputStream::WriteRawToArray(const void* data, int size, uint8* target) {
  memcpy(target, data, size);
  return target + size;
}

inline uint8* CodedOutputStream::WriteStringWithSizeToArray(const string& str, uint8* target) {
  target = WriteVarint32ToArray(static_cast<uint32>(str.size()), target);
  return WriteStringToArray(str, target);
}

}  // namespace io

namespace internal {
namespace {

// WireFormatLite::Write<Type>ToArray as the image inlines it: forced, because our inliner leaves a call where a unit has
// several.
#define IBLIS_WRITE_TO_ARRAY(NAME, TYPE, WIRETYPE)                                                        \
  __forceinline uint8* Inline_Write##NAME##ToArray(int field_number, TYPE value, uint8* target) {         \
    target = WireFormatLite::WriteTagToArray(field_number, WireFormatLite::WIRETYPE, target);             \
    return WireFormatLite::Write##NAME##NoTagToArray(value, target);                                      \
  }

IBLIS_WRITE_TO_ARRAY(Int32, int32, WIRETYPE_VARINT)
IBLIS_WRITE_TO_ARRAY(Int64, int64, WIRETYPE_VARINT)
IBLIS_WRITE_TO_ARRAY(UInt32, uint32, WIRETYPE_VARINT)
IBLIS_WRITE_TO_ARRAY(UInt64, uint64, WIRETYPE_VARINT)
IBLIS_WRITE_TO_ARRAY(SInt32, int32, WIRETYPE_VARINT)
IBLIS_WRITE_TO_ARRAY(SInt64, int64, WIRETYPE_VARINT)
IBLIS_WRITE_TO_ARRAY(Fixed32, uint32, WIRETYPE_FIXED32)
IBLIS_WRITE_TO_ARRAY(Fixed64, uint64, WIRETYPE_FIXED64)
IBLIS_WRITE_TO_ARRAY(Float, float, WIRETYPE_FIXED32)
IBLIS_WRITE_TO_ARRAY(Double, double, WIRETYPE_FIXED64)
IBLIS_WRITE_TO_ARRAY(Bool, bool, WIRETYPE_VARINT)

#undef IBLIS_WRITE_TO_ARRAY

__forceinline uint8* Inline_WriteStringToArray(int field_number, const string& value, uint8* target) {
  target = WireFormatLite::WriteTagToArray(field_number, WireFormatLite::WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(static_cast<uint32>(value.size()), target);
  const int size = static_cast<int>(value.size());
  memcpy(target, value.data(), size);
  return target + size;
}

// WireFormatLite::WriteUInt64ToArray (and WriteInt64ToArray: the linker folded them).
// 0x0000000140711FE0
__declspec(noinline) uint8* WireFormatLite_WriteUInt64ToArray(int field_number, uint64 value, uint8* target) {
  return Inline_WriteUInt64ToArray(field_number, value, target);
}

// WireFormatLite::WriteUInt32ToArray.
// 0x0000000140719C70
__declspec(noinline) uint8* WireFormatLite_WriteUInt32ToArray(int field_number, uint32 value, uint8* target) {
  return Inline_WriteUInt32ToArray(field_number, value, target);
}

// WireFormatLite::WriteBoolToArray.
// 0x000000014071CC80
__declspec(noinline) uint8* WireFormatLite_WriteBoolToArray(int field_number, bool value, uint8* target) {
  return Inline_WriteBoolToArray(field_number, value, target);
}

// WireFormatLite::WriteStringToArray (and WriteBytesToArray: the linker folded them).
// 0x0000000140713C40
__declspec(noinline) uint8* WireFormatLite_WriteStringToArray(int field_number, const string& value, uint8* target) {
  return Inline_WriteStringToArray(field_number, value, target);
}

// WireFormatLite::WriteFixed32ToArray.
// 0x0000000140A6C720
__declspec(noinline) uint8* WireFormatLite_WriteFixed32ToArray(int field_number, uint32 value, uint8* target) {
  return Inline_WriteFixed32ToArray(field_number, value, target);
}

// WireFormatLite::WriteFixed64ToArray.
// 0x0000000140A6C790
__declspec(noinline) uint8* WireFormatLite_WriteFixed64ToArray(int field_number, uint64 value, uint8* target) {
  return Inline_WriteFixed64ToArray(field_number, value, target);
}

// WireFormatLite::WriteDoubleToArray.
// 0x0000000140A93C50
__declspec(noinline) uint8* WireFormatLite_WriteDoubleToArray(int field_number, double value, uint8* target) {
  return Inline_WriteDoubleToArray(field_number, value, target);
}

}  // namespace

// The writers a unit says were kept: a call to the copy above.
#ifdef IBLIS_KEPT_UInt32
__forceinline uint8* WireFormatLite::WriteUInt32ToArray(int field_number, uint32 value, uint8* target) {
  return WireFormatLite_WriteUInt32ToArray(field_number, value, target);
}
#endif
#ifdef IBLIS_KEPT_UInt64
__forceinline uint8* WireFormatLite::WriteUInt64ToArray(int field_number, uint64 value, uint8* target) {
  return WireFormatLite_WriteUInt64ToArray(field_number, value, target);
}
__forceinline uint8* WireFormatLite::WriteInt64ToArray(int field_number, int64 value, uint8* target) {
  return WireFormatLite_WriteUInt64ToArray(field_number, value, target);
}
#endif
#ifdef IBLIS_KEPT_Bool
__forceinline uint8* WireFormatLite::WriteBoolToArray(int field_number, bool value, uint8* target) {
  return WireFormatLite_WriteBoolToArray(field_number, value, target);
}
#endif
#ifdef IBLIS_KEPT_String
__forceinline uint8* WireFormatLite::WriteStringToArray(int field_number, const string& value, uint8* target) {
  return WireFormatLite_WriteStringToArray(field_number, value, target);
}
__forceinline uint8* WireFormatLite::WriteBytesToArray(int field_number, const string& value, uint8* target) {
  return WireFormatLite_WriteStringToArray(field_number, value, target);
}
#endif
#ifdef IBLIS_KEPT_Fixed32
__forceinline uint8* WireFormatLite::WriteFixed32ToArray(int field_number, uint32 value, uint8* target) {
  return WireFormatLite_WriteFixed32ToArray(field_number, value, target);
}
__forceinline uint8* WireFormatLite::WriteSFixed32ToArray(int field_number, int32 value, uint8* target) {
  return WireFormatLite_WriteFixed32ToArray(field_number, value, target);
}
#endif
#ifdef IBLIS_KEPT_Fixed64
__forceinline uint8* WireFormatLite::WriteFixed64ToArray(int field_number, uint64 value, uint8* target) {
  return WireFormatLite_WriteFixed64ToArray(field_number, value, target);
}
__forceinline uint8* WireFormatLite::WriteSFixed64ToArray(int field_number, int64 value, uint8* target) {
  return WireFormatLite_WriteFixed64ToArray(field_number, value, target);
}
#endif
#ifdef IBLIS_KEPT_Double
__forceinline uint8* WireFormatLite::WriteDoubleToArray(int field_number, double value, uint8* target) {
  return WireFormatLite_WriteDoubleToArray(field_number, value, target);
}
#endif
}  // namespace internal
}  // namespace protobuf
}  // namespace google
