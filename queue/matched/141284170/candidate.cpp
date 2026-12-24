// RepeatedPtrField<bgs::protocol::profanity::v1::WordFilter>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace profanity { namespace v1 { class WordFilter; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::profanity::v1::WordFilter* RepeatedPtrField< ::bgs::protocol::profanity::v1::WordFilter>::Add();   // 0x0000000141284170
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/profanity_filter_config.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace profanity {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static WordFilter* WordFilter_default_instance_;   // 0x0000000141E10340
}  // namespace v1
}  // namespace profanity
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::profanity::v1::WordFilter::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  regex_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::profanity::v1::WordFilter::WordFilter()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.profanity.v1.WordFilter)
}

IBLIS_SHDTOR void bgs::protocol::profanity::v1::WordFilter::SharedDtor() {
  if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete type_;
  }
  if (regex_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete regex_;
  }
  if (this != WordFilter_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::profanity::v1::WordFilter::~WordFilter() {
  // @@protoc_insertion_point(destructor:bgs.protocol.profanity.v1.WordFilter)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x0000000141284170
template <> ::bgs::protocol::profanity::v1::WordFilter* RepeatedPtrField< ::bgs::protocol::profanity::v1::WordFilter>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
