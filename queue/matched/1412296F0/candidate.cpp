// bgs::protocol::block_list::v1::client::BlockedPlayer::New, as protoc wrote it in block_list_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v1/block_list_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace block_list {
namespace v1 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BlockedPlayer* BlockedPlayer_default_instance_;   // 0x0000000141E0FFD8
}  // namespace client
}  // namespace v1
}  // namespace block_list
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::block_list::v1::client::BlockedPlayer::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  battle_tag_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  creation_time_us_ = GOOGLE_ULONGLONG(0);
  modified_time_us_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::block_list::v1::client::BlockedPlayer::BlockedPlayer()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.block_list.v1.client.BlockedPlayer)
}

// 0x00000001412296F0
bgs::protocol::block_list::v1::client::BlockedPlayer* bgs::protocol::block_list::v1::client::BlockedPlayer::New() const {
  return new BlockedPlayer;
}
