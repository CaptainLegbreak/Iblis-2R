// RepeatedPtrField<bgs::protocol::friends::v2::client::SentInvitation>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace friends { namespace v2 { namespace client { class SentInvitation; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::friends::v2::client::SentInvitation* RepeatedPtrField< ::bgs::protocol::friends::v2::client::SentInvitation>::Add();   // 0x0000000141244530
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
static SentInvitation* SentInvitation_default_instance_;   // 0x0000000141E0FC40
}  // namespace client
}  // namespace v2
}  // namespace friends
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::friends::v2::client::SentInvitation::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  id_ = GOOGLE_ULONGLONG(0);
  target_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  level_ = 0u;
  program_ = 0u;
  creation_time_s_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::friends::v2::client::SentInvitation::SentInvitation()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.friends.v2.client.SentInvitation)
}

namespace google {
namespace protobuf {

// 0x0000000141244530
template <> ::bgs::protocol::friends::v2::client::SentInvitation* RepeatedPtrField< ::bgs::protocol::friends::v2::client::SentInvitation>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
