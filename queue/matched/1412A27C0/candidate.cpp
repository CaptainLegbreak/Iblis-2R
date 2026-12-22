// bgs::protocol::session::v1::GameSessionInfo::~GameSessionInfo, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameSessionInfo* GameSessionInfo_default_instance_;   // 0x0000000141E10450
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::session::v1::GameSessionInfo::SharedDtor() {
  if (this != GameSessionInfo_default_instance_) {
    delete location_;
    delete igr_id_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::GameSessionInfo::~GameSessionInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.GameSessionInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::GameSessionInfo::GameSessionInfo() {}

// 0x00000001412A27C0 thunk vdtor:bgs::protocol::session::v1::GameSessionInfo
