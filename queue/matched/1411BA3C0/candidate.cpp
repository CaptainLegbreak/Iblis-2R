// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::~GetSessionStateByBenefactorRequest, as protoc wrote it in session_service.pb.cc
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
static GetSessionStateByBenefactorRequest* GetSessionStateByBenefactorRequest_default_instance_;   // 0x0000000141E0FAC8
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::SharedDtor() {
  if (benefactor_uuid_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete benefactor_uuid_;
  }
  if (this != GetSessionStateByBenefactorRequest_default_instance_) {
    delete benefactor_handle_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::~GetSessionStateByBenefactorRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.GetSessionStateByBenefactorRequest)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::GetSessionStateByBenefactorRequest() {}

// 0x00000001411BA3C0 thunk vdtor:bgs::protocol::session::v1::GetSessionStateByBenefactorRequest
