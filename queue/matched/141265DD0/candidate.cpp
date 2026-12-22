// bgs::protocol::channel::v2::server::MemberStateChangedNotification::IsInitialized, as protoc wrote it in channel_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/server/v2/channel_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141265DD0
bool bgs::protocol::channel::v2::server::MemberStateChangedNotification::IsInitialized() const {

  if (has_agent_id()) {
    if (!this->agent_id().IsInitialized()) return false;
  }
  if (has_channel_id()) {
    if (!this->channel_id().IsInitialized()) return false;
  }
  if (!::google::protobuf::internal::AllAreInitialized(this->assignment())) return false;
  return true;
}
