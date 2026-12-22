// bgs::protocol::FloatFieldRestriction::~FloatFieldRestriction, as protoc wrote it in field_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/global_extensions/field_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FloatFieldRestriction* FloatFieldRestriction_default_instance_;   // 0x0000000141E103E0
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::FloatFieldRestriction::SharedDtor() {
  if (this != FloatFieldRestriction_default_instance_) {
    delete limits_;
  }
}

IBLIS_DTOR bgs::protocol::FloatFieldRestriction::~FloatFieldRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.FloatFieldRestriction)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::FloatFieldRestriction::FloatFieldRestriction() {}

// 0x0000000141292FA0 thunk vdtor:bgs::protocol::FloatFieldRestriction
