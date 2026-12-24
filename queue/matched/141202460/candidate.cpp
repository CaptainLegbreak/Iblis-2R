// bgs::protocol::whisper::v1::Whisper::mutable_message_id, as protoc wrote it in whisper_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_Whisper_message_id
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "bgs/low/pb/client/message_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::MessageId::SharedCtor() {
  _cached_size_ = 0;
  epoch_ = GOOGLE_ULONGLONG(0);
  position_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::MessageId::MessageId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.MessageId)
}

IBLIS_SHDTOR void bgs::protocol::MessageId::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::MessageId::~MessageId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.MessageId)
  SharedDtor();
}

// 0x0000000141202460
::bgs::protocol::MessageId* bgs::protocol::whisper::v1::Whisper::mutable_message_id() {
  set_has_message_id();
  if (message_id_ == NULL) message_id_ = new ::bgs::protocol::MessageId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.whisper.v1.Whisper.message_id)
  return message_id_;
}
