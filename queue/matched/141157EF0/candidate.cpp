// bgs::protocol::channel::v2::MemberAttributeChangedNotification::mutable_assignment, as protoc wrote it in channel_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_MemberAttributeChangedNotification_assignment
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static AttributeAssignment* AttributeAssignment_default_instance_;   // 0x0000000141D20808
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::AttributeAssignment::SharedCtor() {
  _cached_size_ = 0;
  member_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::AttributeAssignment::AttributeAssignment()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.AttributeAssignment)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::AttributeAssignment::SharedDtor() {
  if (this != AttributeAssignment_default_instance_) {
    delete member_id_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::AttributeAssignment::~AttributeAssignment() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.AttributeAssignment)
  SharedDtor();
}

// 0x0000000141157EF0
::bgs::protocol::channel::v2::AttributeAssignment* bgs::protocol::channel::v2::MemberAttributeChangedNotification::mutable_assignment() {
  set_has_assignment();
  if (assignment_ == NULL) assignment_ = new ::bgs::protocol::channel::v2::AttributeAssignment;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.channel.v2.MemberAttributeChangedNotification.assignment)
  return assignment_;
}
