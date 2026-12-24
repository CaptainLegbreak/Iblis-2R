// bgs::protocol::whisper::v1::WhisperNotification::mutable_whisper, as protoc wrote it in whisper_listener.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_WhisperNotification_whisper
#include "bgs/low/pb/client/whisper_listener.pb.h"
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

// 0x0000000141179D00
::bgs::protocol::whisper::v1::Whisper* bgs::protocol::whisper::v1::WhisperNotification::mutable_whisper() {
  set_has_whisper();
  if (whisper_ == NULL) whisper_ = new ::bgs::protocol::whisper::v1::Whisper;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.whisper.v1.WhisperNotification.whisper)
  return whisper_;
}
