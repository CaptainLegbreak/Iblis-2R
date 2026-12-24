// RepeatedPtrField<bgs::protocol::notification::v2::client::Notification>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace notification { namespace v2 { namespace client { class Notification; }}}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::notification::v2::client::Notification* RepeatedPtrField< ::bgs::protocol::notification::v2::client::Notification>::Add();   // 0x00000001412B7150
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Notification* Notification_default_instance_;   // 0x0000000141E10118
}  // namespace client
}  // namespace v2
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v2::client::Notification::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  sender_ = NULL;
  target_ = NULL;
  creation_time_ms_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v2::client::Notification::Notification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v2.client.Notification)
}

namespace google {
namespace protobuf {

// 0x00000001412B7150
template <> ::bgs::protocol::notification::v2::client::Notification* RepeatedPtrField< ::bgs::protocol::notification::v2::client::Notification>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
