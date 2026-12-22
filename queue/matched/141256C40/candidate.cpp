// bgs::protocol::GetEventOptions::New, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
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

// 0x0000000141256C40
bgs::protocol::GetEventOptions* bgs::protocol::GetEventOptions::New() const {
  return new GetEventOptions;
}
