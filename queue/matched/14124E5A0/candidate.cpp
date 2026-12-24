// bgs::protocol::notification::v2::client::Notification::Clear, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#include "bgs/low/pb/client/api/client/v2/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014124E5A0
void bgs::protocol::notification::v2::client::Notification::Clear() {
  if (_has_bits_[0 / 32] & 23) {
    if (has_type()) {
      if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        type_->clear();
      }
    }
    if (has_sender()) {
      if (sender_ != NULL) sender_->::bgs::protocol::notification::v2::client::UserDescription::Clear();
    }
    if (has_target()) {
      if (target_ != NULL) target_->::bgs::protocol::notification::v2::client::UserDescription::Clear();
    }
    creation_time_ms_ = GOOGLE_ULONGLONG(0);
  }
  attribute_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
