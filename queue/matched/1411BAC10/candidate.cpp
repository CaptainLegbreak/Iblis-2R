// bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::IsInitialized, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BAC10
bool bgs::protocol::session::v1::GetSessionStateByBenefactorRequest::IsInitialized() const {

  if (has_benefactor_handle()) {
    if (!this->benefactor_handle().IsInitialized()) return false;
  }
  return true;
}
