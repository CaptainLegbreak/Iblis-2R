// RepeatedPtrField<bgs::protocol::friends::v2::client::ReceivedInvitation>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace friends { namespace v2 { namespace client { class ReceivedInvitation; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::friends::v2::client::ReceivedInvitation* RepeatedPtrField< ::bgs::protocol::friends::v2::client::ReceivedInvitation>::Add();   // 0x0000000141244620
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/friends_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace friends {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ReceivedInvitation* ReceivedInvitation_default_instance_;   // 0x0000000141E0FBF0
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::ReceivedInvitation::SharedCtor() {
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  inviter_ = NULL;
  invitee_ = NULL;
  level_ = 0u;
  program_ = 0u;
  creation_time_s_ = GOOGLE_ULONGLONG(0);
  expiration_time_s_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::ReceivedInvitation::ReceivedInvitation()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.ReceivedInvitation)
}

IBLIS_SHDTOR void bgs::protocol::friends::v2::client::ReceivedInvitation::SharedDtor() {
  if (this != ReceivedInvitation_default_instance_) {
    delete inviter_;
    delete invitee_;
  }
}

IBLIS_DTOR bgs::protocol::friends::v2::client::ReceivedInvitation::~ReceivedInvitation() {
  // @@protoc_insertion_point(destructor:bgs.protocol.friends.v2.client.ReceivedInvitation)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x0000000141244620
template <> ::bgs::protocol::friends::v2::client::ReceivedInvitation* RepeatedPtrField< ::bgs::protocol::friends::v2::client::ReceivedInvitation>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
