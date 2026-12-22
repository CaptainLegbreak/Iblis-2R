// bgs::protocol::session::v1::GetGameSessionInfoResponse::Clear, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BE1D0
void bgs::protocol::session::v1::GetGameSessionInfoResponse::Clear() {
  if (has_session_info()) {
    if (session_info_ != NULL) session_info_->::bgs::protocol::session::v1::GameSessionInfo::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
