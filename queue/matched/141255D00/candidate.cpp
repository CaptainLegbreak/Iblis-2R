// bgs::protocol::notification::v1::Notification::IsInitialized, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141255D00
bool bgs::protocol::notification::v1::Notification::IsInitialized() const {
  if ((_has_bits_[0] & 0x00000006) != 0x00000006) return false;

  if (has_sender_id()) {
    if (!this->sender_id().IsInitialized()) return false;
  }
  if (has_target_id()) {
    if (!this->target_id().IsInitialized()) return false;
  }
  if (!::google::protobuf::internal::AllAreInitialized(this->attribute())) return false;
  if (has_sender_account_id()) {
    if (!this->sender_account_id().IsInitialized()) return false;
  }
  if (has_target_account_id()) {
    if (!this->target_account_id().IsInitialized()) return false;
  }
  if (has_forwarding_identity()) {
    if (!this->forwarding_identity().IsInitialized()) return false;
  }
  return true;
}
