// Blizzard::Telemetry::Fenway::Client::AutoMapSettings::ByteSize, as protoc wrote it in settings_game_automap.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_automap.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407517F0
int Blizzard::Telemetry::Fenway::Client::AutoMapSettings::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional uint32 automap_size = 1;
    if (has_automap_size()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->automap_size());
    }

    // optional uint32 mini_map_location = 2;
    if (has_mini_map_location()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->mini_map_location());
    }

    // optional uint32 opacity_fade_mode = 3;
    if (has_opacity_fade_mode()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::UInt32Size(
          this->opacity_fade_mode());
    }

    // optional int32 custom_opacity = 4;
    if (has_custom_opacity()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->custom_opacity());
    }

    // optional bool center_when_cleared = 5;
    if (has_center_when_cleared()) {
      total_size += 1 + 1;
    }

    // optional bool show_party = 6;
    if (has_show_party()) {
      total_size += 1 + 1;
    }

    // optional bool show_names = 7;
    if (has_show_names()) {
      total_size += 1 + 1;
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
