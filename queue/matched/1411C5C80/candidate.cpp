// bgs::protocol::Identity::~Identity, as protoc wrote it in entity_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/entity_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Identity* Identity_default_instance_;   // 0x0000000141E0FB78
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::Identity::SharedDtor() {
  if (this != Identity_default_instance_) {
    delete account_id_;
    delete game_account_id_;
  }
}

IBLIS_DTOR bgs::protocol::Identity::~Identity() {
  // @@protoc_insertion_point(destructor:bgs.protocol.Identity)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::Identity::Identity() {}

// 0x00000001411C5C80 thunk vdtor:bgs::protocol::Identity
