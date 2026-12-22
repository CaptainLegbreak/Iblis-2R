// bgs::protocol::whisper::v1::WhisperNotification::Clear, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411FF710
void bgs::protocol::whisper::v1::WhisperNotification::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_subscriber_id()) {
      if (subscriber_id_ != NULL) subscriber_id_->::bgs::protocol::account::v1::AccountId::Clear();
    }
    if (has_whisper()) {
      if (whisper_ != NULL) whisper_->::bgs::protocol::whisper::v1::Whisper::Clear();
    }
    if (has_sender_battle_tag()) {
      if (sender_battle_tag_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        sender_battle_tag_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
