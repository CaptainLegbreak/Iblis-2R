// bgs::protocol::channel::v2::server::ChannelStateChangedNotification::mutable_assignment, as protoc wrote it in channel_listener.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_ChannelStateChangedNotification_assignment
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
#include "bgs/low/pb/client/api/server/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ChannelStateAssignment* ChannelStateAssignment_default_instance_;   // 0x0000000141E10510
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::ChannelStateAssignment::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  privacy_level_ = 1;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::ChannelStateAssignment::ChannelStateAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.ChannelStateAssignment)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::ChannelStateAssignment::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != ChannelStateAssignment_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::ChannelStateAssignment::~ChannelStateAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.ChannelStateAssignment)
  SharedDtor();
}

// 0x0000000141262670
::bgs::protocol::channel::v2::ChannelStateAssignment* bgs::protocol::channel::v2::server::ChannelStateChangedNotification::mutable_assignment() {
  set_has_assignment();
  if (assignment_ == NULL) assignment_ = new ::bgs::protocol::channel::v2::ChannelStateAssignment;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.server.ChannelStateChangedNotification.assignment)
  return assignment_;
}
