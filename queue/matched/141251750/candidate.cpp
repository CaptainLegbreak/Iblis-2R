// bgs::protocol::notification::v1::PublishRequest::Clear, as protoc wrote it in notification_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141251750
void bgs::protocol::notification::v1::PublishRequest::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_target()) {
      if (target_ != NULL) target_->::bgs::protocol::notification::v1::Target::Clear();
    }
    if (has_notification()) {
      if (notification_ != NULL) notification_->::bgs::protocol::notification::v1::Notification::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
