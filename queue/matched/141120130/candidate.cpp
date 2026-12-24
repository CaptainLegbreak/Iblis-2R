// bgs::protocol::whisper::v1::GetWhisperMessagesRequest::mutable_options, as protoc wrote it in whisper_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_GetWhisperMessagesRequest_options
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::GetEventOptions::SharedCtor() {
  _cached_size_ = 0;
  fetch_from_ = GOOGLE_ULONGLONG(0);
  fetch_until_ = GOOGLE_ULONGLONG(0);
  max_events_ = 0u;
  order_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::GetEventOptions::GetEventOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.GetEventOptions)
}

IBLIS_SHDTOR void bgs::protocol::GetEventOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::GetEventOptions::~GetEventOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.GetEventOptions)
  SharedDtor();
}

// 0x0000000141120130
::bgs::protocol::GetEventOptions* bgs::protocol::whisper::v1::GetWhisperMessagesRequest::mutable_options() {
  set_has_options();
  if (options_ == NULL) options_ = new ::bgs::protocol::GetEventOptions;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.whisper.v1.GetWhisperMessagesRequest.options)
  return options_;
}
