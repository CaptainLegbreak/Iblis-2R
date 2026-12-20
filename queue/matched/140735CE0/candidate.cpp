// WireFormatLite::ReadRepeatedPrimitive<int32, TYPE_INT32> as protobuf 2.6.1 publishes it (wire_format_lite_inl.h),
// out of line, with ReadPrimitive and CodedInputStream::ReadVarint32 inlined, and
// ReadVarint32's fallback from coded_stream.cc as LTCG inlined it (coded_stream_ltcg.h).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<int32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

// 0x0000000140735CE0
bool sub_0000000140735CE0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField< ::google::protobuf::int32>* value)
{
  using ::google::protobuf::internal::WireFormatLite;
  (void)tag_size;  // unused.
  ::google::protobuf::RepeatedField< ::google::protobuf::int32>* values = value;
  ::google::protobuf::int32 v;
  if (!WireFormatLite::ReadPrimitive< ::google::protobuf::int32, WireFormatLite::TYPE_INT32>(input, &v)) return false;
  values->Add(v);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!WireFormatLite::ReadPrimitive< ::google::protobuf::int32, WireFormatLite::TYPE_INT32>(input, &v)) return false;
    values->AddAlreadyReserved(v);
    elements_already_reserved--;
  }
  return true;
}
