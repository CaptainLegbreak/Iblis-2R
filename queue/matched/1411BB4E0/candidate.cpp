// bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::IsInitialized, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BB4E0
bool bgs::protocol::session::v1::GetSessionStateByBenefactorResponse::IsInitialized() const {

  if (has_benefactor_handle()) {
    if (!this->benefactor_handle().IsInitialized()) return false;
  }
  if (!::google::protobuf::internal::AllAreInitialized(this->session())) return false;
  return true;
}
