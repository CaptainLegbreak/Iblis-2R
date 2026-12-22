// bgs::protocol::SignedFieldRestriction::~SignedFieldRestriction, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SignedFieldRestriction* SignedFieldRestriction_default_instance_;   // 0x0000000141E103A8
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::SignedFieldRestriction::SharedDtor() {
  if (this != SignedFieldRestriction_default_instance_) {
    delete limits_;
  }
}

IBLIS_DTOR bgs::protocol::SignedFieldRestriction::~SignedFieldRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.SignedFieldRestriction)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::SignedFieldRestriction::SignedFieldRestriction() {}

// 0x0000000141291EB0 thunk vdtor:bgs::protocol::SignedFieldRestriction
