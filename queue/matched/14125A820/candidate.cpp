// bgs::protocol::whisper::v1::SendWhisperResponse::Clear, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014125A820
void bgs::protocol::whisper::v1::SendWhisperResponse::Clear() {
  if (has_whisper()) {
    if (whisper_ != NULL) whisper_->::bgs::protocol::whisper::v1::Whisper::Clear();
  }
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
  mutable_unknown_fields()->Clear();
}
