// bgs::protocol::whisper::v1::SendOptions::Clear, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412052E0
void bgs::protocol::whisper::v1::SendOptions::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_target_id()) {
      if (target_id_ != NULL) target_id_->::bgs::protocol::account::v1::AccountId::Clear();
    }
    if (has_content()) {
      if (content_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        content_->clear();
      }
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
