// WireFormatLite::ReadPackedPrimitive<uint32, TYPE_UINT32> as protobuf 2.6.1 publishes it (wire_format_lite_inl.h),
// out of line; its ReadPrimitive is the out-of-line copy at 0x140711F50, as the image calls it, and PopLimit and
// ReadVarint32's fallback are inline from coded_stream.cc as LTCG left them (coded_stream_ltcg.h).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/repeated_field.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<uint32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// 0x0000000140736280
bool sub_0000000140736280(::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values)
{
  ::google::protobuf::uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  ::google::protobuf::io::CodedInputStream::Limit limit = input->PushLimit(length);
  while (input->BytesUntilLimit() > 0) {
    ::google::protobuf::uint32 value;
    if (!sub_0000000140711F50(input, &value)) return false;
    values->Add(value);
  }
  input->PopLimit(limit);
  return true;
}
