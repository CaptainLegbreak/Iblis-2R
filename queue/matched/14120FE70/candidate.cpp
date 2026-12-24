// WireFormatLite::ReadPackedFixedSizePrimitive<float, TYPE_FLOAT> as protobuf 2.6.1 publishes it
// (wire_format_lite_inl.h), out of line. PROTOBUF_LITTLE_ENDIAN is not defined for x64 MSVC in 2.6.1, so the fast path
// reserves and reads value by value; ReadPrimitive is the out-of-line copy at 0x1406E4260, as the image calls it.
// BytesUntilTotalBytesLimit and BytesUntilLimit are inline here from coded_stream.cc, as LTCG left them.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include <limits.h>

namespace google {
namespace protobuf {
template <> void RepeatedField<float>::Reserve(int new_size);   // 0x0000000140A01AA0

namespace io {

inline int CodedInputStream::BytesUntilLimit() const {
  if (current_limit_ == INT_MAX) return -1;
  int current_position = CurrentPosition();

  return current_limit_ - current_position;
}

inline int CodedInputStream::BytesUntilTotalBytesLimit() const {
  if (total_bytes_limit_ == INT_MAX) return -1;
  return total_bytes_limit_ - CurrentPosition();
}

}  // namespace io
}  // namespace protobuf
}  // namespace google

bool sub_00000001406E4260(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406E4260

// 0x000000014120FE70
bool sub_000000014120FE70(::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField<float>* values)
{
  using ::google::protobuf::uint32;
  using ::google::protobuf::int64;
  typedef float CType;
  uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  const uint32 old_entries = values->size();
  const uint32 new_entries = length / sizeof(CType);
  const uint32 new_bytes = new_entries * sizeof(CType);
  if (new_bytes != length) return false;
  // We would *like* to pre-allocate the buffer to write into (for
  // speed), but *must* avoid performing a very large allocation due
  // to a malicious user-supplied "length" above.
  int64 bytes_limit = input->BytesUntilTotalBytesLimit();
  if (bytes_limit == -1) {
    bytes_limit = input->BytesUntilLimit();
  } else {
    bytes_limit =
        ::google::protobuf::min(bytes_limit, static_cast<int64>(input->BytesUntilLimit()));
  }
  if (bytes_limit >= new_bytes) {
    // Fast-path that pre-allocates *values to the final size.
    values->Reserve(old_entries + new_entries);
    CType value;
    for (int i = 0; i < new_entries; ++i) {
      uint32 temp;
      if (!sub_00000001406E4260(input, &temp)) return false;
      value = ::google::protobuf::internal::WireFormatLite::DecodeFloat(temp);
      values->AddAlreadyReserved(value);
    }
  } else {
    // This is the slow-path case where "length" may be too large to
    // safely allocate.  We read as much as we can into *values
    // without pre-allocating "length" bytes.
    CType value;
    for (uint32 i = 0; i < new_entries; ++i) {
      uint32 temp;
      if (!sub_00000001406E4260(input, &temp)) return false;
      value = ::google::protobuf::internal::WireFormatLite::DecodeFloat(temp);
      values->Add(value);
    }
  }
  return true;
}
