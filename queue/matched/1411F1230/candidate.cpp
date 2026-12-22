// bgs::protocol::channel::v2::MemberAttributeChangedNotification::New, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::channel::v2::MemberAttributeChangedNotification::SharedCtor() {
  _cached_size_ = 0;
  agent_id_ = NULL;
  subscriber_id_ = NULL;
  channel_id_ = NULL;
  assignment_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::MemberAttributeChangedNotification::MemberAttributeChangedNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.MemberAttributeChangedNotification)
}

// 0x00000001411F1230
bgs::protocol::channel::v2::MemberAttributeChangedNotification* bgs::protocol::channel::v2::MemberAttributeChangedNotification::New() const {
  return new MemberAttributeChangedNotification;
}
