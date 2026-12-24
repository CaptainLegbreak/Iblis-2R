// bgs::protocol::whisper::v1::SendWhisperRequest::mutable_whisper, as protoc wrote it in whisper_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_SendWhisperRequest_whisper
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace whisper {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SendOptions* SendOptions_default_instance_;   // 0x0000000141E0FE30
}  // namespace v1
}  // namespace whisper
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::whisper::v1::SendOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  target_id_ = NULL;
  content_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::SendOptions::SendOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.SendOptions)
}

IBLIS_SHDTOR void bgs::protocol::whisper::v1::SendOptions::SharedDtor() {
  if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete content_;
  }
  if (this != SendOptions_default_instance_) {
    delete target_id_;
  }
}

IBLIS_DTOR bgs::protocol::whisper::v1::SendOptions::~SendOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.whisper.v1.SendOptions)
  SharedDtor();
}

// 0x000000014111FFE0
::bgs::protocol::whisper::v1::SendOptions* bgs::protocol::whisper::v1::SendWhisperRequest::mutable_whisper() {
  set_has_whisper();
  if (whisper_ == NULL) whisper_ = new ::bgs::protocol::whisper::v1::SendOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.whisper.v1.SendWhisperRequest.whisper)
  return whisper_;
}
