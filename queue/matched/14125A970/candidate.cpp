// bgs::protocol::whisper::v1::SendWhisperResponse::SerializeWithCachedSizes, as protoc wrote it in whisper_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014125A970
void bgs::protocol::whisper::v1::SendWhisperResponse::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.whisper.v1.SendWhisperResponse)
  // optional .bgs.protocol.whisper.v1.Whisper whisper = 1;
  if (has_whisper()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->whisper(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.whisper.v1.SendWhisperResponse)
}
