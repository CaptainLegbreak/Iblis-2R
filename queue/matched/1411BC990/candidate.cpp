// bgs::protocol::session::v1::GetSessionStateResponse::IsInitialized, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BC990
bool bgs::protocol::session::v1::GetSessionStateResponse::IsInitialized() const {

  if (has_handle()) {
    if (!this->handle().IsInitialized()) return false;
  }
  if (has_session()) {
    if (!this->session().IsInitialized()) return false;
  }
  return true;
}
