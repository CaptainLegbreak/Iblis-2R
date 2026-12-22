// bgs::protocol::whisper::v1::AdvanceClearTimeNotification::SerializeWithCachedSizes, as protoc wrote it in whisper_listener.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/whisper_listener.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141201E80
void bgs::protocol::whisper::v1::AdvanceClearTimeNotification::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.whisper.v1.AdvanceClearTimeNotification)
  // optional .bgs.protocol.account.v1.AccountId subscriber_id = 1;
  if (has_subscriber_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->subscriber_id(), output);
  }

  // optional .bgs.protocol.account.v1.AccountId sender_id = 2;
  if (has_sender_id()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->sender_id(), output);
  }

  // optional uint64 clear_time = 3;
  if (has_clear_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(3, this->clear_time(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.whisper.v1.AdvanceClearTimeNotification)
}
