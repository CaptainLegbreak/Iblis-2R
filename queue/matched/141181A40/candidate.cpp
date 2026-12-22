// bgs::protocol::account::v1::GameTimeInfo::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141181A40
void bgs::protocol::account::v1::GameTimeInfo::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.GameTimeInfo)
  // optional bool is_unlimited_play_time = 3;
  if (has_is_unlimited_play_time()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(3, this->is_unlimited_play_time(), output);
  }

  // optional uint64 play_time_expires = 5;
  if (has_play_time_expires()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(5, this->play_time_expires(), output);
  }

  // optional bool is_subscription = 6;
  if (has_is_subscription()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->is_subscription(), output);
  }

  // optional bool is_recurring_subscription = 7;
  if (has_is_recurring_subscription()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->is_recurring_subscription(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.GameTimeInfo)
}
