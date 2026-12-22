// bgs::protocol::whisper::v1::SendWhisperRequest::IsInitialized, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014125A680
bool bgs::protocol::whisper::v1::SendWhisperRequest::IsInitialized() const {

  if (has_agent_id()) {
    if (!this->agent_id().IsInitialized()) return false;
  }
  if (has_whisper()) {
    if (!this->whisper().IsInitialized()) return false;
  }
  return true;
}
