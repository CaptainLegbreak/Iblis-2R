// WireFormatLite::ReadRepeatedPrimitive<int64, TYPE_INT64> as protobuf 2.6.1 publishes it (wire_format_lite_inl.h),
// out of line, with ReadPrimitive and CodedInputStream::ReadVarint64 inlined.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<int64>::Reserve(int new_size);   // 0x0000000140A7B6B0
}  // namespace protobuf
}  // namespace google

// 0x0000000141191DE0
bool sub_0000000141191DE0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField< ::google::protobuf::int64>* values)
{
  using ::google::protobuf::internal::WireFormatLite;
  (void)tag_size;  // unused.
  ::google::protobuf::int64 value;
  if (!WireFormatLite::ReadPrimitive< ::google::protobuf::int64, WireFormatLite::TYPE_INT64>(input, &value)) return false;
  values->Add(value);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!WireFormatLite::ReadPrimitive< ::google::protobuf::int64, WireFormatLite::TYPE_INT64>(input, &value)) return false;
    values->AddAlreadyReserved(value);
    elements_already_reserved--;
  }
  return true;
}
