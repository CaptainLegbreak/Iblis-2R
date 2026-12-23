// WireFormatLite::WriteStringToArray of protobuf 2.6.1, which this image keeps out of line.
#define IBLIS_WRITE_TO_ARRAY_BODIES
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000140713C40
uint8* WireFormatLite::WriteStringToArray(int field_number, const string& value, uint8* target)
{
  return Inline_WriteStringToArray(field_number, value, target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
