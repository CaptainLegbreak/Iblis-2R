// bgs::protocol::challenge::v1::ChallengeExternalResult::Clear, as protoc wrote it in challenge_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/challenge_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412C2450
void bgs::protocol::challenge::v1::ChallengeExternalResult::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_request_token()) {
      if (request_token_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        request_token_->clear();
      }
    }
    passed_ = true;
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
