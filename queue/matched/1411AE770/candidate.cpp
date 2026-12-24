// RepeatedPtrField<bgs::protocol::channel::v2::ChannelInvitation>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace channel { namespace v2 { class ChannelInvitation; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::channel::v2::ChannelInvitation* RepeatedPtrField< ::bgs::protocol::channel::v2::ChannelInvitation>::Add();   // 0x00000001411AE770
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelInvitation::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  inviter_ = NULL;
  invitee_ = NULL;
  channel_ = NULL;
  slot_ = NULL;
  creation_time_ = GOOGLE_ULONGLONG(0);
  expiration_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelInvitation::ChannelInvitation()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelInvitation)
}

namespace google {
namespace protobuf {

// 0x00000001411AE770
template <> ::bgs::protocol::channel::v2::ChannelInvitation* RepeatedPtrField< ::bgs::protocol::channel::v2::ChannelInvitation>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
