// bgs::protocol::account::v1::PlayScheduleRestriction::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141180550
void bgs::protocol::account::v1::PlayScheduleRestriction::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.PlayScheduleRestriction)
  // repeated bool play_schedule = 1;
  for (int i = 0; i < this->play_schedule_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      1, this->play_schedule(i), output);
  }

  // optional string timezone = 2;
  if (has_timezone()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->timezone(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.PlayScheduleRestriction)
}
