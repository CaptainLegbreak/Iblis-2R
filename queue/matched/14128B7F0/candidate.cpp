// bgs::protocol::authentication::v2::client::LogonCompleteNotification::Clear, as protoc wrote it in authentication_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/authentication_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014128B7F0
void bgs::protocol::authentication::v2::client::LogonCompleteNotification::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    error_code_ = 0u;
    if (has_record()) {
      if (record_ != NULL) record_->::bgs::protocol::authentication::v2::client::LogonRecord::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
