// Blizzard::Telemetry::Fenway::Client::MouseClick::SerializeWithCachedSizes, as protoc wrote it in client_mouse_click.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_mouse_click.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140744280
void Blizzard::Telemetry::Fenway::Client::MouseClick::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.MouseClick)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->user_data(), output);
  }

  // optional int32 mouse_x = 2;
  if (has_mouse_x()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(2, this->mouse_x(), output);
  }

  // optional int32 mouse_y = 3;
  if (has_mouse_y()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(3, this->mouse_y(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MouseClick.MouseButton mouse_button = 4;
  if (has_mouse_button()) {
    ::google::protobuf::internal::WireFormatLite::WriteEnum(
      4, this->mouse_button(), output);
  }

  // optional int32 screen_width = 5;
  if (has_screen_width()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(5, this->screen_width(), output);
  }

  // optional int32 screen_height = 6;
  if (has_screen_height()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(6, this->screen_height(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.MouseClick)
}
