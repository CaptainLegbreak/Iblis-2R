// bgs::protocol::UnsignedIntRange::~UnsignedIntRange, as protoc wrote it in range.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/range.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::UnsignedIntRange::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::UnsignedIntRange::~UnsignedIntRange() {
  // @@protoc_insertion_point(destructor:bgs.protocol.UnsignedIntRange)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::UnsignedIntRange::UnsignedIntRange() {}

// 0x00000001412C3290 thunk vdtor:bgs::protocol::UnsignedIntRange
