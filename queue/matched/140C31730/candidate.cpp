// RepeatedPtrField<bgs::protocol::v2::Attribute>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace v2 { class Attribute; }}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::v2::Attribute* RepeatedPtrField< ::bgs::protocol::v2::Attribute>::Add();   // 0x0000000140C31730
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Attribute* Attribute_default_instance_;   // 0x0000000141E0FB88
}  // namespace v2
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::v2::Attribute::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  value_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::v2::Attribute::Attribute()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.v2.Attribute)
}

namespace google {
namespace protobuf {

// 0x0000000140C31730
template <> ::bgs::protocol::v2::Attribute* RepeatedPtrField< ::bgs::protocol::v2::Attribute>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
