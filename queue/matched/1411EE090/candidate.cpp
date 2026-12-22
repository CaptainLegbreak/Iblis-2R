// bgs::protocol::channel::v2::SendSuggestionRequest::Clear, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// channel_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::channel::v2::SendSuggestionOptions::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_channel_id()) {
      if (channel_id_ != NULL) channel_id_->::bgs::protocol::channel::v2::ChannelId::Clear();
    }
    if (has_target_id()) {
      if (target_id_ != NULL) target_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_approval_id()) {
      if (approval_id_ != NULL) approval_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001411EE090
void bgs::protocol::channel::v2::SendSuggestionRequest::Clear() {
  if (_has_bits_[0 / 32] & 3) {
    if (has_agent_id()) {
      if (agent_id_ != NULL) agent_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::channel::v2::SendSuggestionOptions::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
