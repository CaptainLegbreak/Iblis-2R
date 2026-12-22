// bgs::protocol::MessageFieldRestriction::~MessageFieldRestriction, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::MessageFieldRestriction::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::MessageFieldRestriction::~MessageFieldRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.MessageFieldRestriction)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::MessageFieldRestriction::MessageFieldRestriction() {}

// 0x00000001412944D0 thunk vdtor:bgs::protocol::MessageFieldRestriction
