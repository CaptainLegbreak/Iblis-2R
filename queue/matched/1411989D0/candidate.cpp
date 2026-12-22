// bgs::protocol::Attribute::~Attribute, as protoc wrote it in attribute_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/attribute_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Attribute* Attribute_default_instance_;   // 0x0000000141E0F988
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::Attribute::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != Attribute_default_instance_) {
    delete value_;
  }
}

IBLIS_DTOR bgs::protocol::Attribute::~Attribute() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Attribute)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::Attribute::Attribute() {}

// 0x00000001411989D0 thunk vdtor:bgs::protocol::Attribute
