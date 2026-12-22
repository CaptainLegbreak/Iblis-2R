// bgs::protocol::session::v1::UpdateSessionRequest::Clear, as protoc wrote it in session_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/session_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411B92F0
void bgs::protocol::session::v1::UpdateSessionRequest::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_identity()) {
      if (identity_ != NULL) identity_->::bgs::protocol::account::v1::Identity::Clear();
    }
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::session::v1::SessionOptions::Clear();
    }
    if (has_session_id()) {
      if (session_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        session_id_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
