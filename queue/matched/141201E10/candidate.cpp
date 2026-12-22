// bgs::protocol::whisper::v1::AdvanceClearTimeNotification::New, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::whisper::v1::AdvanceClearTimeNotification::SharedCtor() {
  _cached_size_ = 0;
  subscriber_id_ = NULL;
  sender_id_ = NULL;
  clear_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::whisper::v1::AdvanceClearTimeNotification::AdvanceClearTimeNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.whisper.v1.AdvanceClearTimeNotification)
}

// 0x0000000141201E10
bgs::protocol::whisper::v1::AdvanceClearTimeNotification* bgs::protocol::whisper::v1::AdvanceClearTimeNotification::New() const {
  return new AdvanceClearTimeNotification;
}
