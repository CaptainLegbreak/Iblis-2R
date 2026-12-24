// WireFormatLite::WriteMessageNoVirtualToArray<bgs::protocol::FloatFieldRestriction>, from google/protobuf/wire_format_lite_inl.h
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x0000000141210AB0
template <> uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::FloatFieldRestriction>(
    int field_number, const ::bgs::protocol::FloatFieldRestriction& value,
    uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(
    value.::bgs::protocol::FloatFieldRestriction::GetCachedSize(), target);
  return value.::bgs::protocol::FloatFieldRestriction
      ::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
