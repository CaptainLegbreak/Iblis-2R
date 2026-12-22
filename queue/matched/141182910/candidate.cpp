// bgs::protocol::account::v1::GameStatus::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141182910
void bgs::protocol::account::v1::GameStatus::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.GameStatus)
  // optional bool is_suspended = 4;
  if (has_is_suspended()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(4, this->is_suspended(), output);
  }

  // optional bool is_banned = 5;
  if (has_is_banned()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->is_banned(), output);
  }

  // optional uint64 suspension_expires = 6;
  if (has_suspension_expires()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(6, this->suspension_expires(), output);
  }

  // optional fixed32 program = 7;
  if (has_program()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(7, this->program(), output);
  }

  // optional bool is_locked = 8;
  if (has_is_locked()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(8, this->is_locked(), output);
  }

  // optional bool is_bam_unlockable = 9;
  if (has_is_bam_unlockable()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(9, this->is_bam_unlockable(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.GameStatus)
}
