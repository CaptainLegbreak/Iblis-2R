// bgs::protocol::session::v1::SessionState::IsInitialized, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A2150
bool bgs::protocol::session::v1::SessionState::IsInitialized() const {

  if (has_handle()) {
    if (!this->handle().IsInitialized()) return false;
  }
  if (has_igr_id()) {
    if (!this->igr_id().IsInitialized()) return false;
  }
  return true;
}
