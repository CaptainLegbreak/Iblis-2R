// RepeatedPtrField<bgs::protocol::notification::v1::Target>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace notification { namespace v1 { class Target; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::notification::v1::Target* RepeatedPtrField< ::bgs::protocol::notification::v1::Target>::Add();   // 0x0000000141255E60
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace notification {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Target* Target_default_instance_;   // 0x0000000141E10158
}  // namespace v1
}  // namespace notification
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::notification::v1::Target::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  identity_ = NULL;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::notification::v1::Target::Target()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.notification.v1.Target)
}

IBLIS_SHDTOR void bgs::protocol::notification::v1::Target::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (this != Target_default_instance_) {
    delete identity_;
  }
}

IBLIS_DTOR bgs::protocol::notification::v1::Target::~Target() {
  // @@protoc_insertion_point(destructor:bgs.protocol.notification.v1.Target)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x0000000141255E60
template <> ::bgs::protocol::notification::v1::Target* RepeatedPtrField< ::bgs::protocol::notification::v1::Target>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
