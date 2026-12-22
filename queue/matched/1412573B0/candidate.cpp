// bgs::protocol::ViewMarker::~ViewMarker, as protoc wrote it in event_view_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/event_view_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::ViewMarker::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::ViewMarker::~ViewMarker() {
  // @@protoc_insertion_point(destructor:bgs.protocol.ViewMarker)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::ViewMarker::ViewMarker() {}

// 0x00000001412573B0 thunk vdtor:bgs::protocol::ViewMarker
