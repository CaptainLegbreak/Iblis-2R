// The Write functions of protobuf v2.6.1's wire_format_lite.cc (BSD-3-Clause, Google Inc.) that link-time code
// generation inlined into every generated SerializeWithCachedSizes function (forced here: our inliner stops sooner). WriteFixed32, WriteFloat and the string
// and bytes writers stay out of line in this image: wire_format_lite.h declares them with their addresses.
#pragma once
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message_lite.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
namespace io {

// coded_stream.cc's, inlined where a packed fixed32 or float is written.
__forceinline void CodedOutputStream::WriteLittleEndian32(uint32 value) {
  uint8 bytes[sizeof(value)];

  bool use_fast = buffer_size_ >= sizeof(value);
  uint8* ptr = use_fast ? buffer_ : bytes;

  WriteLittleEndian32ToArray(value, ptr);

  if (use_fast) {
    Advance(sizeof(value));
  } else {
    WriteRaw(bytes, sizeof(value));
  }
}

}  // namespace io
namespace internal {

#define IBLIS_WRITE(NAME, TYPE, WIRETYPE)                                                             \
  __forceinline void WireFormatLite::Write##NAME(int field_number, TYPE value, io::CodedOutputStream* output) { \
    WriteTag(field_number, WIRETYPE, output);                                                          \
    Write##NAME##NoTag(value, output);                                                                 \
  }

IBLIS_WRITE(Int32, int32, WIRETYPE_VARINT)
IBLIS_WRITE(Int64, int64, WIRETYPE_VARINT)
IBLIS_WRITE(UInt32, uint32, WIRETYPE_VARINT)
IBLIS_WRITE(UInt64, uint64, WIRETYPE_VARINT)
IBLIS_WRITE(SInt32, int32, WIRETYPE_VARINT)
IBLIS_WRITE(SInt64, int64, WIRETYPE_VARINT)
IBLIS_WRITE(Fixed64, uint64, WIRETYPE_FIXED64)
IBLIS_WRITE(SFixed64, int64, WIRETYPE_FIXED64)
IBLIS_WRITE(Double, double, WIRETYPE_FIXED64)
IBLIS_WRITE(Bool, bool, WIRETYPE_VARINT)
IBLIS_WRITE(Enum, int, WIRETYPE_VARINT)

#undef IBLIS_WRITE

// WriteFixed32 and WriteFloat where they were inlined whole (most callers call them: wire_format_lite.h).
__forceinline void Inline_WriteFixed32(int field_number, uint32 value, io::CodedOutputStream* output) {
  WireFormatLite::WriteTag(field_number, WireFormatLite::WIRETYPE_FIXED32, output);
  WireFormatLite::WriteFixed32NoTag(value, output);
}

__forceinline void Inline_WriteFloat(int field_number, float value, io::CodedOutputStream* output) {
  WireFormatLite::WriteTag(field_number, WireFormatLite::WIRETYPE_FIXED32, output);
  WireFormatLite::WriteFloatNoTag(value, output);
}

__forceinline void WireFormatLite::WriteMessageMaybeToArray(int field_number,
                                                     const MessageLite& value,
                                                     io::CodedOutputStream* output) {
  WriteTag(field_number, WIRETYPE_LENGTH_DELIMITED, output);
  const int size = value.GetCachedSize();
  output->WriteVarint32(size);

  uint8* target = output->GetDirectBufferForNBytesAndAdvance(size);
  if (target != NULL) {
    uint8* end = value.SerializeWithCachedSizesToArray(target);
    GOOGLE_DCHECK_EQ(end - target, size);
  } else {
    value.SerializeWithCachedSizes(output);
  }
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
