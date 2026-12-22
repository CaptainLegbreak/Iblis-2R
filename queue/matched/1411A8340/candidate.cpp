// bgs::protocol::channel::v2::ChannelMembershipState::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411A8340
bool bgs::protocol::channel::v2::ChannelMembershipState::IsInitialized() const {

  if (!::google::protobuf::internal::AllAreInitialized(this->description())) return false;
  if (!::google::protobuf::internal::AllAreInitialized(this->invitation())) return false;
  return true;
}
