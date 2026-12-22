// bgs::protocol::account::v1::GameAccountFieldTags::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141179A20
void bgs::protocol::account::v1::GameAccountFieldTags::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.GameAccountFieldTags)
  // optional fixed32 game_level_info_tag = 2;
  if (has_game_level_info_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(2, this->game_level_info_tag(), output);
  }

  // optional fixed32 game_time_info_tag = 3;
  if (has_game_time_info_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(3, this->game_time_info_tag(), output);
  }

  // optional fixed32 game_status_tag = 4;
  if (has_game_status_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(4, this->game_status_tag(), output);
  }

  // optional fixed32 raf_info_tag = 5;
  if (has_raf_info_tag()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(5, this->raf_info_tag(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.GameAccountFieldTags)
}
