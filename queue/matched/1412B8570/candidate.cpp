// bgs::protocol::recent_players::v1::client::RecentPlayersAddedNotification::SerializeWithCachedSizesToArray, as protoc wrote it in recent_players_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "bgs/low/pb/client/api/client/v1/recent_players_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::bgs::protocol::recent_players::v1::client::RecentPlayer>(int field_number_arg, const ::bgs::protocol::recent_players::v1::client::RecentPlayer& value, uint8* target);   // 0x00000001411DC110

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// 0x00000001412B8570
::google::protobuf::uint8* bgs::protocol::recent_players::v1::client::RecentPlayersAddedNotification::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:bgs.protocol.recent_players.v1.client.RecentPlayersAddedNotification)
  // optional uint64 agent_account_id = 1;
  if (has_agent_account_id()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->agent_account_id(), target);
  }

  // repeated .bgs.protocol.recent_players.v1.client.RecentPlayer player = 2;
  for (int i = 0; i < this->player_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->player(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:bgs.protocol.recent_players.v1.client.RecentPlayersAddedNotification)
  return target;
}
