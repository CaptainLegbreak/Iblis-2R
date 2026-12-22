// bgs::protocol::whisper::v1::Whisper::IsInitialized, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141204530
bool bgs::protocol::whisper::v1::Whisper::IsInitialized() const {

  if (has_sender_id()) {
    if (!this->sender_id().IsInitialized()) return false;
  }
  if (has_recipient_id()) {
    if (!this->recipient_id().IsInitialized()) return false;
  }
  return true;
}
