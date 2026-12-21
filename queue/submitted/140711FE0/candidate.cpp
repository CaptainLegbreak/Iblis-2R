// WireFormatLite::WriteUInt64ToArray of protobuf 2.6.1, which this image keeps out of line.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000140711FE0
uint8* sub_0000000140711FE0(int field_number, uint64 value, uint8* target)
{
  return Inline_WriteUInt64ToArray(field_number, value, target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
