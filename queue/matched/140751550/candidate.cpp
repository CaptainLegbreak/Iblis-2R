// Blizzard::Telemetry::Fenway::Client::AutoMapSettings::SerializeWithCachedSizes, as protoc wrote it in settings_game_automap.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_game_automap.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140751550
void Blizzard::Telemetry::Fenway::Client::AutoMapSettings::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.AutoMapSettings)
  // optional uint32 automap_size = 1;
  if (has_automap_size()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(1, this->automap_size(), output);
  }

  // optional uint32 mini_map_location = 2;
  if (has_mini_map_location()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(2, this->mini_map_location(), output);
  }

  // optional uint32 opacity_fade_mode = 3;
  if (has_opacity_fade_mode()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(3, this->opacity_fade_mode(), output);
  }

  // optional int32 custom_opacity = 4;
  if (has_custom_opacity()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(4, this->custom_opacity(), output);
  }

  // optional bool center_when_cleared = 5;
  if (has_center_when_cleared()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(5, this->center_when_cleared(), output);
  }

  // optional bool show_party = 6;
  if (has_show_party()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(6, this->show_party(), output);
  }

  // optional bool show_names = 7;
  if (has_show_names()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(7, this->show_names(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.AutoMapSettings)
}
