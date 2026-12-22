// bgs::protocol::account::v1::ParentalControlInfo::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014117FB40
void bgs::protocol::account::v1::ParentalControlInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.ParentalControlInfo)
  // optional string timezone = 3;
  if (has_timezone()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->timezone(), output);
  }

  // optional uint32 minutes_per_day = 4;
  if (has_minutes_per_day()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->minutes_per_day(), output);
  }

  // optional uint32 minutes_per_week = 5;
  if (has_minutes_per_week()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(5, this->minutes_per_week(), output);
  }

  // optional bool can_receive_voice = 6;
  if (has_can_receive_voice()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->can_receive_voice(), output);
  }

  // optional bool can_send_voice = 7;
  if (has_can_send_voice()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->can_send_voice(), output);
  }

  // repeated bool play_schedule = 8;
  for (int i = 0; i < this->play_schedule_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      8, this->play_schedule(i), output);
  }

  // optional bool can_join_group = 9;
  if (has_can_join_group()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->can_join_group(), output);
  }

  // optional bool can_use_profile = 10;
  if (has_can_use_profile()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(10, this->can_use_profile(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.ParentalControlInfo)
}
