// RepeatedPtrField<bgs::protocol::ContentHandle>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { class ContentHandle; }}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::ContentHandle* RepeatedPtrField< ::bgs::protocol::ContentHandle>::Add();   // 0x00000001411F5A10
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/content_handle_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ContentHandle* ContentHandle_default_instance_;   // 0x0000000141D20D80
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::ContentHandle::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  region_ = 0u;
  usage_ = 0u;
  hash_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  proto_url_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::ContentHandle::ContentHandle()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.ContentHandle)
}

namespace google {
namespace protobuf {

// 0x00000001411F5A10
template <> ::bgs::protocol::ContentHandle* RepeatedPtrField< ::bgs::protocol::ContentHandle>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
