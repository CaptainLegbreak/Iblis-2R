// Bodies from protobuf v2.6.1's io/coded_stream.cc (BSD-3-Clause, Google Inc.) that link-time code generation
// inlined into the image's callers (ReadVarint32's fallback, PopLimit): include this after coded_stream.h in a unit
// whose code has them inline. ReadVarint32FromArray stays out of line at 0x1409F12E0, but is
// defined here so the compiler knows the registers it leaves alone, as LTCG did (0x1406A2250).
#pragma once
#include "google/protobuf/io/coded_stream.h"

// PopLimit: the compiler decides, unless a unit says link-time code generation inlined it (__forceinline).
#ifndef IBLIS_POP_LIMIT
#define IBLIS_POP_LIMIT inline
#endif

namespace google {
namespace protobuf {
namespace io {

// The unnamed namespace of the original gives its functions a name made from the file's path. A unit that needs the same names from a copy of
// itself (match.py compiles one to leave out arguments the link dropped) defines IBLIS_NAMED_VARINT: static, in io itself.
#ifdef IBLIS_NAMED_VARINT
#define IBLIS_VARINT_LINKAGE static
#else
#define IBLIS_VARINT_LINKAGE
namespace {
#endif

static const int kMaxVarintBytes = 10;
static const int kMaxVarint32Bytes = 5;

// 0x00000001409F12E0
IBLIS_VARINT_LINKAGE __declspec(noinline) const uint8* ReadVarint32FromArray(const uint8* buffer, uint32* value)
{
  // Fast path:  We have enough bytes left in the buffer to guarantee that
  // this read won't cross the end, so we can skip the checks.
  const uint8* ptr = buffer;
  uint32 b;
  uint32 result;

  b = *(ptr++); result  = b      ; if (!(b & 0x80)) goto done;
  result -= 0x80;
  b = *(ptr++); result += b <<  7; if (!(b & 0x80)) goto done;
  result -= 0x80 << 7;
  b = *(ptr++); result += b << 14; if (!(b & 0x80)) goto done;
  result -= 0x80 << 14;
  b = *(ptr++); result += b << 21; if (!(b & 0x80)) goto done;
  result -= 0x80 << 21;
  b = *(ptr++); result += b << 28; if (!(b & 0x80)) goto done;
  // "result -= 0x80 << 28" is irrevelant.

  // If the input is larger than 32 bits, we still need to read it all
  // and discard the high-order bits.
  for (int i = 0; i < kMaxVarintBytes - kMaxVarint32Bytes; i++) {
    b = *(ptr++); if (!(b & 0x80)) goto done;
  }

  // We have overrun the maximum size of a varint (10 bytes).  Assume
  // the data is corrupt.
  return NULL;

 done:
  *value = result;
  return ptr;
}

#ifndef IBLIS_NAMED_VARINT
}  // namespace
#endif

inline bool CodedInputStream::ReadVarint32Slow(uint32* value) {
  uint64 result;
  // Directly invoke ReadVarint64Fallback, since we already tried to optimize
  // for one-byte varints.
  if (!ReadVarint64Fallback(&result)) return false;
  *value = (uint32)result;
  return true;
}

inline bool CodedInputStream::ReadVarint32Fallback(uint32* value) {
  if (BufferSize() >= kMaxVarintBytes ||
      // Optimization:  If the varint ends at exactly the end of the buffer,
      // we can detect that and still use the fast path.
      (buffer_end_ > buffer_ && !(buffer_end_[-1] & 0x80))) {
    const uint8* end = ReadVarint32FromArray(buffer_, value);
    if (end == NULL) return false;
    buffer_ = end;
    return true;
  } else {
    // Really slow case: we will incur the cost of an extra function call here,
    // but moving this out of line reduces the size of this function, which
    // improves the common case. In micro benchmarks, this is worth about 10-15%
    return ReadVarint32Slow(value);
  }
}

IBLIS_POP_LIMIT void CodedInputStream::RecomputeBufferLimits() {
  buffer_end_ += buffer_size_after_limit_;
  int closest_limit = min(current_limit_, total_bytes_limit_);
  if (closest_limit < total_bytes_read_) {
    // The limit position is in the current buffer.  We must adjust
    // the buffer size accordingly.
    buffer_size_after_limit_ = total_bytes_read_ - closest_limit;
    buffer_end_ -= buffer_size_after_limit_;
  } else {
    buffer_size_after_limit_ = 0;
  }
}

IBLIS_POP_LIMIT void CodedInputStream::PopLimit(Limit limit) {
  // The limit passed in is actually the *old* limit, which we returned from
  // PushLimit().
  current_limit_ = limit;
  RecomputeBufferLimits();

  // We may no longer be at a legitimate message end.  ReadTag() needs to be
  // called again to find out.
  legitimate_message_end_ = false;
}

// io/coded_stream.cc; inlined into every ByteSize.
inline int CodedOutputStream::VarintSize32Fallback(uint32 value) {
  if (value < (1 << 7)) {
    return 1;
  } else if (value < (1 << 14)) {
    return 2;
  } else if (value < (1 << 21)) {
    return 3;
  } else if (value < (1 << 28)) {
    return 4;
  } else {
    return 5;
  }
}

}  // namespace io
}  // namespace protobuf
}  // namespace google
