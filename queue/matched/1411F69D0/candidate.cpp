// bgs::protocol::channel::v2::SuggestionAddedNotification::Clear, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// channel_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::channel::v2::Suggestion::Clear() {
  if (_has_bits_[0 / 32] & 15) {
    if (has_channel_id()) {
      if (channel_id_ != NULL) channel_id_->::bgs::protocol::channel::v2::ChannelId::Clear();
    }
    if (has_suggester()) {
      if (suggester_ != NULL) suggester_->::bgs::protocol::channel::v2::MemberDescription::Clear();
    }
    if (has_suggestee()) {
      if (suggestee_ != NULL) suggestee_->::bgs::protocol::channel::v2::MemberDescription::Clear();
    }
    creation_time_ = GOOGLE_ULONGLONG(0);
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001411F69D0
void bgs::protocol::channel::v2::SuggestionAddedNotification::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_agent_id()) {
      if (agent_id_ != NULL) agent_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_subscriber_id()) {
      if (subscriber_id_ != NULL) subscriber_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_suggestion()) {
      if (suggestion_ != NULL) suggestion_->::bgs::protocol::channel::v2::Suggestion::Clear();
    }
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
