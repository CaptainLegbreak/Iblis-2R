// bgs::protocol::GetEventOptions::~GetEventOptions, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::GetEventOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::GetEventOptions::~GetEventOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.GetEventOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::GetEventOptions::GetEventOptions() {}

// 0x0000000141256BD0 thunk vdtor:bgs::protocol::GetEventOptions
