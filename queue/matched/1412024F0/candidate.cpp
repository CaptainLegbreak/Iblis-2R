// bgs::protocol::whisper::v1::WhisperView::mutable_view_marker, as protoc wrote it in whisper_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_WhisperView_view_marker
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::ViewMarker::SharedCtor() {
  _cached_size_ = 0;
  last_read_time_ = GOOGLE_ULONGLONG(0);
  last_message_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::ViewMarker::ViewMarker()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.ViewMarker)
}

IBLIS_SHDTOR void bgs::protocol::ViewMarker::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::ViewMarker::~ViewMarker() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ViewMarker)
  SharedDtor();
}

// 0x00000001412024F0
::bgs::protocol::ViewMarker* bgs::protocol::whisper::v1::WhisperView::mutable_view_marker() {
  set_has_view_marker();
  if (view_marker_ == NULL) view_marker_ = new ::bgs::protocol::ViewMarker;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.whisper.v1.WhisperView.view_marker)
  return view_marker_;
}
