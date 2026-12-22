// bgs::protocol::FloatRange::~FloatRange, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::FloatRange::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::FloatRange::~FloatRange() {
  // @@protoc_insertion_point(destructor:bgs.protocol.FloatRange)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::FloatRange::FloatRange() {}

// 0x00000001412C38A0 thunk vdtor:bgs::protocol::FloatRange
