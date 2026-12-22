// bgs::protocol::account::v2::Identity::~Identity, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v2 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static Identity* Identity_default_instance_;   // 0x0000000141E104C0
}  // namespace v2
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::account::v2::Identity::SharedDtor() {
  if (this != Identity_default_instance_) {
    delete game_account_;
  }
}

IBLIS_DTOR bgs::protocol::account::v2::Identity::~Identity() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v2.Identity)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v2::Identity::Identity() {}

// 0x00000001412ABFB0 thunk vdtor:bgs::protocol::account::v2::Identity
