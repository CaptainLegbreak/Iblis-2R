// bgs::protocol::whisper::v1::SendOptions::IsInitialized, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141205A20
bool bgs::protocol::whisper::v1::SendOptions::IsInitialized() const {

  if (has_target_id()) {
    if (!this->target_id().IsInitialized()) return false;
  }
  return true;
}
