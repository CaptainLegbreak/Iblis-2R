// bgs::protocol::whisper::v1::AdvanceClearTimeNotification::IsInitialized, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001412022A0
bool bgs::protocol::whisper::v1::AdvanceClearTimeNotification::IsInitialized() const {

  if (has_subscriber_id()) {
    if (!this->subscriber_id().IsInitialized()) return false;
  }
  if (has_sender_id()) {
    if (!this->sender_id().IsInitialized()) return false;
  }
  return true;
}
