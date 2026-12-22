// bgs::protocol::session::v1::GetSessionStateResponse::Clear, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411BC3D0
void bgs::protocol::session::v1::GetSessionStateResponse::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_handle()) {
      if (handle_ != NULL) handle_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_session()) {
      if (session_ != NULL) session_->::bgs::protocol::session::v1::SessionState::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
