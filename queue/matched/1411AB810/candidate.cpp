// bgs::protocol::channel::v2::SendSuggestionOptions::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411AB810
bool bgs::protocol::channel::v2::SendSuggestionOptions::IsInitialized() const {

  if (has_channel_id()) {
    if (!this->channel_id().IsInitialized()) return false;
  }
  if (has_target_id()) {
    if (!this->target_id().IsInitialized()) return false;
  }
  if (has_approval_id()) {
    if (!this->approval_id().IsInitialized()) return false;
  }
  return true;
}
