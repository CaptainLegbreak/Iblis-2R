// bgs::protocol::channel::v2::Suggestion::IsInitialized, as protoc wrote it in channel_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/api/client/v2/channel_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001411AC380
bool bgs::protocol::channel::v2::Suggestion::IsInitialized() const {

  if (has_channel_id()) {
    if (!this->channel_id().IsInitialized()) return false;
  }
  if (has_suggester()) {
    if (!this->suggester().IsInitialized()) return false;
  }
  if (has_suggestee()) {
    if (!this->suggestee().IsInitialized()) return false;
  }
  return true;
}
