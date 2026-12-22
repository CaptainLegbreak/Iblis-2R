// Blizzard::Telemetry::Fenway::Client::MouseClick::ByteSize, as protoc wrote it in client_mouse_click.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_mouse_click.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407445C0
int Blizzard::Telemetry::Fenway::Client::MouseClick::ByteSize() const {
  int total_size = 0;

  if (_has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 1;
    if (has_user_data()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::MessageSizeNoVirtual(
          this->user_data());
    }

    // optional int32 mouse_x = 2;
    if (has_mouse_x()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->mouse_x());
    }

    // optional int32 mouse_y = 3;
    if (has_mouse_y()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->mouse_y());
    }

    // optional .Blizzard.Telemetry.Fenway.Client.MouseClick.MouseButton mouse_button = 4;
    if (has_mouse_button()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::EnumSize(this->mouse_button());
    }

    // optional int32 screen_width = 5;
    if (has_screen_width()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->screen_width());
    }

    // optional int32 screen_height = 6;
    if (has_screen_height()) {
      total_size += 1 +
        ::google::protobuf::internal::WireFormatLite::Int32Size(
          this->screen_height());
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
