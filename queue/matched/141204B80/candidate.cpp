// bgs::protocol::whisper::v1::WhisperView::SerializeWithCachedSizes, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141204B80
void bgs::protocol::whisper::v1::WhisperView::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.whisper.v1.WhisperView)
  // optional .bgs.protocol.account.v1.AccountId sender_id = 1;
  if (has_sender_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->sender_id(), output);
  }

  // optional .bgs.protocol.ViewMarker view_marker = 2;
  if (has_view_marker()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->view_marker(), output);
  }

  // optional string sender_battle_tag = 3;
  if (has_sender_battle_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->sender_battle_tag(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.whisper.v1.WhisperView)
}
