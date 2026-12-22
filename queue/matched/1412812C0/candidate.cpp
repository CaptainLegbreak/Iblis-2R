// bgs::protocol::session::v2::client::BenefactorState::~BenefactorState, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BenefactorState* BenefactorState_default_instance_;   // 0x0000000141E10328
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::session::v2::client::BenefactorState::SharedDtor() {
  if (this != BenefactorState_default_instance_) {
    delete benefactor_id_;
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::BenefactorState::~BenefactorState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.BenefactorState)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v2::client::BenefactorState::BenefactorState() {}

// 0x00000001412812C0 thunk vdtor:bgs::protocol::session::v2::client::BenefactorState
