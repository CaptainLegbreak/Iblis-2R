// Blizzard::Telemetry::Fenway::Client::MouseClick::SerializeWithCachedSizesToArray, as protoc wrote it in client_mouse_click.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_mouse_click.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "client_mouse_click.ltcg.h"

// 0x0000000140744440
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::MouseClick::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.MouseClick)
  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->user_data(), target);
  }

  // optional int32 mouse_x = 2;
  if (has_mouse_x()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(2, this->mouse_x(), target);
  }

  // optional int32 mouse_y = 3;
  if (has_mouse_y()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(3, this->mouse_y(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MouseClick.MouseButton mouse_button = 4;
  if (has_mouse_button()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteEnumToArray(
      4, this->mouse_button(), target);
  }

  // optional int32 screen_width = 5;
  if (has_screen_width()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(5, this->screen_width(), target);
  }

  // optional int32 screen_height = 6;
  if (has_screen_height()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteInt32ToArray(6, this->screen_height(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.MouseClick)
  return target;
}
