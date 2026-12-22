// bgs::protocol::whisper::v1::SendWhisperResponse::IsInitialized, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014125ACA0
bool bgs::protocol::whisper::v1::SendWhisperResponse::IsInitialized() const {

  if (has_whisper()) {
    if (!this->whisper().IsInitialized()) return false;
  }
  return true;
}
