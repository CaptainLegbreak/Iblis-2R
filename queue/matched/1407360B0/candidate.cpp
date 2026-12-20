// WireFormatLite::ReadPackedPrimitive<int32, TYPE_INT32> as protobuf 2.6.1 publishes it (wire_format_lite_inl.h),
// out of line, with ReadPrimitive and CodedInputStream::ReadVarint32 inlined, and ReadVarint32's fallback and PopLimit
// from coded_stream.cc as LTCG inlined them (coded_stream_ltcg.h).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<int32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

// 0x00000001407360B0
bool sub_00000001407360B0(::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField< ::google::protobuf::int32>* values)
{
  using ::google::protobuf::internal::WireFormatLite;
  ::google::protobuf::uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  ::google::protobuf::io::CodedInputStream::Limit limit = input->PushLimit(length);
  while (input->BytesUntilLimit() > 0) {
    ::google::protobuf::int32 value;
    if (!WireFormatLite::ReadPrimitive< ::google::protobuf::int32, WireFormatLite::TYPE_INT32>(input, &value)) return false;
    values->Add(value);
  }
  input->PopLimit(limit);
  return true;
}
