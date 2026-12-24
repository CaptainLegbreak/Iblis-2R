// WireFormatLite::ReadMessageNoVirtual<bgs::protocol::account::v1::AccountFieldOptions>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x000000014118EB50
template <> bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::account::v1::AccountFieldOptions>(
    io::CodedInputStream* input, ::bgs::protocol::account::v1::AccountFieldOptions* value) {
  uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->
      ::bgs::protocol::account::v1::AccountFieldOptions::MergePartialFromCodedStream(input))
    return false;
  // Make sure that parsing stopped when the limit was hit, not at an endgroup
  // tag.
  if (!input->ConsumedEntireMessage()) return false;
  input->PopLimit(limit);
  input->DecrementRecursionDepth();
  return true;
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
