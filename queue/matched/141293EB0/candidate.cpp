// bgs::protocol::EntityIdRestriction::~EntityIdRestriction, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::EntityIdRestriction::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::EntityIdRestriction::~EntityIdRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.EntityIdRestriction)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::EntityIdRestriction::EntityIdRestriction() {}

// 0x0000000141293EB0 thunk vdtor:bgs::protocol::EntityIdRestriction
