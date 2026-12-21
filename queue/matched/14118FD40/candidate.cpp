// WireFormatLite::ReadRepeatedPrimitive<bool, TYPE_BOOL> as protobuf 2.6.1 publishes it (wire_format_lite_inl.h),
// out of line, with ReadPrimitive and CodedInputStream::ReadVarint64 inlined (the fallback stays a call).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<bool>::Reserve(int new_size);   // 0x0000000140A7B8B0
}  // namespace protobuf
}  // namespace google

// 0x000000014118FD40
bool sub_000000014118FD40(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField<bool>* value)
{
  using ::google::protobuf::internal::WireFormatLite;
  (void)tag_size;  // unused.
  ::google::protobuf::RepeatedField<bool>* values = value;
  bool v;
  if (!WireFormatLite::ReadPrimitive<bool, WireFormatLite::TYPE_BOOL>(input, &v)) return false;
  values->Add(v);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!WireFormatLite::ReadPrimitive<bool, WireFormatLite::TYPE_BOOL>(input, &v)) return false;
    values->AddAlreadyReserved(v);
    elements_already_reserved--;
  }
  return true;
}
