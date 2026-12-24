// WireFormatLite::ReadMessageNoVirtual<bgs::protocol::recent_players::v1::client::RecentPlayer>, from google/protobuf/wire_format_lite_inl.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_READ
#define IBLIS_POP_LIMIT __forceinline
#include "bgs/low/pb/client/api/client/v1/recent_players_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

// 0x00000001411DBFF0
template <> bool WireFormatLite::ReadMessageNoVirtual< ::bgs::protocol::recent_players::v1::client::RecentPlayer>(
    io::CodedInputStream* input, ::bgs::protocol::recent_players::v1::client::RecentPlayer* value) {
  uint32 length;
  if (!input->ReadVarint32(&length)) return false;
  if (!input->IncrementRecursionDepth()) return false;
  io::CodedInputStream::Limit limit = input->PushLimit(length);
  if (!value->
      ::bgs::protocol::recent_players::v1::client::RecentPlayer::MergePartialFromCodedStream(input))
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
