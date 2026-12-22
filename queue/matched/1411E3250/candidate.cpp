// bgs::protocol::channel::v2::GetPublicChannelTypesRequest::Clear, as protoc wrote it in channel_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// channel_types.pb.cc, inlined here by link-time code generation
__forceinline void bgs::protocol::channel::v2::GetPublicChannelTypesOptions::Clear() {
  if (has_type()) {
    if (type_ != NULL) type_->::bgs::protocol::channel::v2::UniqueChannelType::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}

// 0x00000001411E3250
void bgs::protocol::channel::v2::GetPublicChannelTypesRequest::Clear() {
  if (_has_bits_[0 / 32] & 7) {
    if (has_agent_id()) {
      if (agent_id_ != NULL) agent_id_->::bgs::protocol::account::v1::GameAccountHandle::Clear();
    }
    if (has_options()) {
      if (options_ != NULL) options_->::bgs::protocol::channel::v2::GetPublicChannelTypesOptions::Clear();
    }
    continuation_ = GOOGLE_ULONGLONG(0);
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
