// bgs::protocol::whisper::v1::WhisperView::IsInitialized, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141180890
bool bgs::protocol::whisper::v1::WhisperView::IsInitialized() const {

  if (has_sender_id()) {
    if (!this->sender_id().IsInitialized()) return false;
  }
  return true;
}
