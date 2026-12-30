// WireFormatLite::ReadRepeatedPrimitive<uint64, TYPE_UINT64> as protobuf 2.6.1 publishes it (wire_format_lite_inl.h),
// out of line, with ReadPrimitive and CodedInputStream::ReadVaruint64 inlined (the fallback stays a call).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/wire_format_lite_inl.h"

namespace google {
namespace protobuf {
template <> void RepeatedField< ::google::protobuf::uint64>::Reserve(int new_size);   // 0x0000000140A019A0
}  // namespace protobuf
}  // namespace google

// 0x000000014110D830
bool sub_000000014110D830(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input,
                          ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* value)
{
  using ::google::protobuf::internal::WireFormatLite;
  (void)tag_size;  // unused.
  ::google::protobuf::RepeatedField< ::google::protobuf::uint64>* values = value;
  ::google::protobuf::uint64 v;
  if (!WireFormatLite::ReadPrimitive< ::google::protobuf::uint64, WireFormatLite::TYPE_UINT64>(input, &v)) return false;
  const ::google::protobuf::uint64 nFirst = v;
  values->Add(nFirst);
  int elements_already_reserved = values->Capacity() - values->size();
  while (elements_already_reserved > 0 && input->ExpectTag(tag)) {
    if (!WireFormatLite::ReadPrimitive< ::google::protobuf::uint64, WireFormatLite::TYPE_UINT64>(input, &v)) return false;
    const ::google::protobuf::uint64 nNext = v;
    values->AddAlreadyReserved(nNext);
    elements_already_reserved--;
  }
  return true;
}
