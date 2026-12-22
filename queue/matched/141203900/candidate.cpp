// bgs::protocol::whisper::v1::Whisper::SerializeWithCachedSizes, as protoc wrote it in whisper_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141203900
void bgs::protocol::whisper::v1::Whisper::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.whisper.v1.Whisper)
  // optional .bgs.protocol.account.v1.AccountId sender_id = 1;
  if (has_sender_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->sender_id(), output);
  }

  // optional .bgs.protocol.account.v1.AccountId recipient_id = 2;
  if (has_recipient_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->recipient_id(), output);
  }

  // optional string content = 3;
  if (has_content()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->content(), output);
  }

  // repeated .bgs.protocol.EmbedInfo embed = 4;
  for (int i = 0; i < this->embed_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->embed(i), output);
  }

  // optional uint64 creation_time = 6;
  if (has_creation_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(6, this->creation_time(), output);
  }

  // optional fixed32 program = 7;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(7, this->program(), output);
  }

  // optional .bgs.protocol.MessageId message_id = 8;
  if (has_message_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->message_id(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.whisper.v1.Whisper)
}
