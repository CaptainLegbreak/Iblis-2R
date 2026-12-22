// bgs::protocol::whisper::v1::AdvanceViewTimeNotification::New, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::whisper::v1::AdvanceViewTimeNotification::SharedCtor() {
  _cached_size_ = 0;
  subscriber_id_ = NULL;
  sender_id_ = NULL;
  view_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::AdvanceViewTimeNotification::AdvanceViewTimeNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.AdvanceViewTimeNotification)
}

// 0x0000000141201040
bgs::protocol::whisper::v1::AdvanceViewTimeNotification* bgs::protocol::whisper::v1::AdvanceViewTimeNotification::New() const {
  return new AdvanceViewTimeNotification;
}
