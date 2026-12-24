// RepeatedPtrField<bgs::protocol::block_list::v1::client::BlockedPlayer>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace block_list { namespace v1 { namespace client { class BlockedPlayer; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::block_list::v1::client::BlockedPlayer* RepeatedPtrField< ::bgs::protocol::block_list::v1::client::BlockedPlayer>::Add();   // 0x000000014122B370
}  // namespace protobuf
}  // namespace google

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

namespace google {
namespace protobuf {

// 0x000000014122B370
template <> ::bgs::protocol::block_list::v1::client::BlockedPlayer* RepeatedPtrField< ::bgs::protocol::block_list::v1::client::BlockedPlayer>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
