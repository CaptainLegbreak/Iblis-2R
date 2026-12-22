// bgs::protocol::session::v1::GetGameSessionInfoRequest::IsInitialized, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BE060
bool bgs::protocol::session::v1::GetGameSessionInfoRequest::IsInitialized() const {

  if (has_handle()) {
    if (!this->handle().IsInitialized()) return false;
  }
  return true;
}
