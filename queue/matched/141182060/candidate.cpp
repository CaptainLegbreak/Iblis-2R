// bgs::protocol::account::v1::GameTimeRemainingInfo::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141182060
void bgs::protocol::account::v1::GameTimeRemainingInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.GameTimeRemainingInfo)
  // optional uint32 minutes_remaining = 1;
  if (has_minutes_remaining()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->minutes_remaining(), output);
  }

  // optional uint32 parental_daily_minutes_remaining = 2;
  if (has_parental_daily_minutes_remaining()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->parental_daily_minutes_remaining(), output);
  }

  // optional uint32 parental_weekly_minutes_remaining = 3;
  if (has_parental_weekly_minutes_remaining()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->parental_weekly_minutes_remaining(), output);
  }

  // optional uint32 seconds_remaining_until_kick = 4 [deprecated = true];
  if (has_seconds_remaining_until_kick()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(4, this->seconds_remaining_until_kick(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.GameTimeRemainingInfo)
}
