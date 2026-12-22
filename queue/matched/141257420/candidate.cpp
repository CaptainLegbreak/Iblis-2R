// bgs::protocol::ViewMarker::New, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x0000000141257420
bgs::protocol::ViewMarker* bgs::protocol::ViewMarker::New() const {
  return new ViewMarker;
}
