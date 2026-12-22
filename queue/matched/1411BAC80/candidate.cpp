// bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::~GetSessionStateByBenefactorResponse, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GetSessionStateByBenefactorResponse* GetSessionStateByBenefactorResponse_default_instance_;   // 0x0000000141E0FB20
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::SharedDtor() {
  if (this != GetSessionStateByBenefactorResponse_default_instance_) {
    delete benefactor_handle_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::~GetSessionStateByBenefactorResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.GetSessionStateByBenefactorResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::GetSessionStateByBenefactorResponse() {}

// 0x00000001411BAC80 thunk vdtor:bgs::protocol::session::v1::GetSessionStateByBenefactorResponse
