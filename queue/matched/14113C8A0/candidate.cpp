// bgs::protocol::session::v1::SessionGameTimeWarningNotification::IsInitialized, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014113C8A0
bool bgs::protocol::session::v1::SessionGameTimeWarningNotification::IsInitialized() const {

  if (has_identity()) {
    if (!this->identity().IsInitialized()) return false;
  }
  return true;
}
