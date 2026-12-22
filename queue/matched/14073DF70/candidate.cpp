// Blizzard::Telemetry::Fenway::Client::CharacterDetails::ByteSize, as protoc wrote it in common_character_details.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "common_character_details.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014073DF70
int Blizzard::Telemetry::Fenway::Client::CharacterDetails::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional string character_id = 1;
    if (has_character_id()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->character_id());
    }

    // optional string character_class = 2;
    if (has_character_class()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->character_class());
    }

    // optional bool is_online = 3;
    if (has_is_online()) {
      total_size += 1 + 1;
    }

    // optional bool is_hardcore = 4;
    if (has_is_hardcore()) {
      total_size += 1 + 1;
    }

    // optional string character_name = 5;
    if (has_character_name()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::StringSize(
          this->character_name());
    }

  }
  if (!unknown_fields().empty()) {
    total_size +=
      ::google::protobuf::internal::WireFormat::ComputeUnknownFieldsSize(
        unknown_fields());
  }
  GOOGLE_SAFE_CONCURRENT_WRITES_BEGIN();
  _cached_size_ = total_size;
  GOOGLE_SAFE_CONCURRENT_WRITES_END();
  return total_size;
}
