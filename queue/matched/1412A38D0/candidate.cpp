// bgs::protocol::session::v1::GameSessionInfo::IsInitialized, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412A38D0
bool bgs::protocol::session::v1::GameSessionInfo::IsInitialized() const {

  if (has_igr_id()) {
    if (!this->igr_id().IsInitialized()) return false;
  }
  return true;
}
