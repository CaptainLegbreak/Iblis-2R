// RepeatedPtrField<bgs::protocol::channel::v2::PublicChannelType>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace channel { namespace v2 { class PublicChannelType; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::channel::v2::PublicChannelType* RepeatedPtrField< ::bgs::protocol::channel::v2::PublicChannelType>::Add();   // 0x00000001411F8970
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace channel {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static PublicChannelType* PublicChannelType_default_instance_;   // 0x0000000141E0F998
}  // namespace v2
}  // namespace channel
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::channel::v2::PublicChannelType::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  type_ = NULL;
  name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  identity_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::channel::v2::PublicChannelType::PublicChannelType()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.channel.v2.PublicChannelType)
}

IBLIS_SHDTOR void bgs::protocol::channel::v2::PublicChannelType::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (identity_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete identity_;
  }
  if (this != PublicChannelType_default_instance_) {
    delete type_;
  }
}

IBLIS_DTOR bgs::protocol::channel::v2::PublicChannelType::~PublicChannelType() {
  // @@protoc_insertion_point(destructor:bgs.protocol.channel.v2.PublicChannelType)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x00000001411F8970
template <> ::bgs::protocol::channel::v2::PublicChannelType* RepeatedPtrField< ::bgs::protocol::channel::v2::PublicChannelType>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
