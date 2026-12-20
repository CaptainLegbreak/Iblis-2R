// WireFormatLite::ReadRepeatedPrimitive<uint32, TYPE_UINT32> as protobuf 2.6.1 publishes it
// (wire_format_lite_inl.h), out of line (ReadRepeatedPrimitiveNoInline); its ReadPrimitive is the out-of-line copy at
// 0x140711F50 rather than the inline template, as the image calls it.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/repeated_field.h"

namespace google {
namespace protobuf {
template <> void RepeatedField<uint32>::Reserve(int new_size);   // 0x0000000140735FB0
}  // namespace protobuf
}  // namespace google

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// 0x0000000140735EB0
bool sub_0000000140735EB0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values)
{
  (void)tag_size;  // unused.
  ::google::protobuf::uint32 value;
  if (!sub_0000000140711F50(input, &value)) return false;
  values->Add(value);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!sub_0000000140711F50(input, &value)) return false;
    values->AddAlreadyReserved(value);
    elements_already_reserved--;
  }
  return true;
}
