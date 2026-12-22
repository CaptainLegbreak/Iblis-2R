// bgs::protocol::account::v1::GameAccountState::SerializeWithCachedSizes, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000141188480
void bgs::protocol::account::v1::GameAccountState::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:bgs.protocol.account.v1.GameAccountState)
  // optional .bgs.protocol.account.v1.GameLevelInfo game_level_info = 1;
  if (has_game_level_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->game_level_info(), output);
  }

  // optional .bgs.protocol.account.v1.GameTimeInfo game_time_info = 2;
  if (has_game_time_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->game_time_info(), output);
  }

  // optional .bgs.protocol.account.v1.GameStatus game_status = 3;
  if (has_game_status()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->game_status(), output);
  }

  // optional .bgs.protocol.account.v1.RAFInfo raf_info = 4;
  if (has_raf_info()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->raf_info(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:bgs.protocol.account.v1.GameAccountState)
}
