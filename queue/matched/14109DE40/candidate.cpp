// RepeatedPtrField<bgs::protocol::whisper::v1::Whisper>::Add, from google/protobuf/repeated_field.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "google/protobuf/repeated_field.h"
namespace bgs { namespace protocol { namespace whisper { namespace v1 { class Whisper; }}}}
namespace google {
namespace protobuf {
template <> ::bgs::protocol::whisper::v1::Whisper* RepeatedPtrField< ::bgs::protocol::whisper::v1::Whisper>::Add();   // 0x000000014109DE40
}  // namespace protobuf
}  // namespace google

#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Whisper* Whisper_default_instance_;   // 0x0000000141D20C18
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::whisper::v1::Whisper::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  sender_id_ = NULL;
  recipient_id_ = NULL;
  content_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  creation_time_ = GOOGLE_ULONGLONG(0);
  program_ = 0u;
  message_id_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::Whisper::Whisper()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.Whisper)
}

IBLIS_SHDTOR void bgs::protocol::whisper::v1::Whisper::SharedDtor() {
  if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete content_;
  }
  if (this != Whisper_default_instance_) {
    delete sender_id_;
    delete recipient_id_;
    delete message_id_;
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::Whisper::~Whisper() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.Whisper)
  SharedDtor();
}

namespace google {
namespace protobuf {

// 0x000000014109DE40
template <> ::bgs::protocol::whisper::v1::Whisper* RepeatedPtrField< ::bgs::protocol::whisper::v1::Whisper>::Add() {
  return RepeatedPtrFieldBase::Add<TypeHandler>();
}

}  // namespace protobuf
}  // namespace google
