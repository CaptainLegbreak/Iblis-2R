// bgs::protocol::notification::v1::Subscription::Clear, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412542A0
void bgs::protocol::notification::v1::Subscription::Clear() {
  if (_has_bits_[0 / 32] & 6) {
    if (has_subscriber()) {
      if (subscriber_ != NULL) subscriber_->::bgs::protocol::account::v1::Identity::Clear();
    }
    delivery_required_ = false;
  }
  target_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
