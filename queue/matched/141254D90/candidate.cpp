// bgs::protocol::notification::v1::Notification::Clear, as protoc wrote it in notification_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_REPEATED_CLEAR __declspec(noinline)
#define IBLIS_LOCAL
#include "bgs/low/pb/client/notification_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141254D90
void bgs::protocol::notification::v1::Notification::Clear() {
  if (_has_bits_[0 / 32] & 247) {
    if (has_sender_id()) {
      if (sender_id_ != NULL) sender_id_->::bgs::protocol::EntityId::Clear();
    }
    if (has_target_id()) {
      if (target_id_ != NULL) target_id_->::bgs::protocol::EntityId::Clear();
    }
    if (has_type()) {
      if (type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        type_->clear();
      }
    }
    if (has_sender_account_id()) {
      if (sender_account_id_ != NULL) sender_account_id_->::bgs::protocol::EntityId::Clear();
    }
    if (has_target_account_id()) {
      if (target_account_id_ != NULL) target_account_id_->::bgs::protocol::EntityId::Clear();
    }
    if (has_sender_battle_tag()) {
      if (sender_battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        sender_battle_tag_->clear();
      }
    }
    if (has_target_battle_tag()) {
      if (target_battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        target_battle_tag_->clear();
      }
    }
  }
  if (has_forwarding_identity()) {
    if (forwarding_identity_ != NULL) forwarding_identity_->::bgs::protocol::account::v1::Identity::Clear();
  }
  attribute_.Clear();
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
