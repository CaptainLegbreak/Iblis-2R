// Blizzard::Telemetry::Fenway::Client::GameClientOpened::SerializeWithCachedSizesToArray, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_WRITER __forceinline
#define IBLIS_KEPT_UInt64
#define IBLIS_KEPT_UInt32
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace google {
namespace protobuf {
namespace internal {

template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UserData>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UserData& value, uint8* target);   // 0x00000001407131E0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::CpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::CpuDetails& value, uint8* target);   // 0x0000000140717C70
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GpuDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GpuDetails& value, uint8* target);   // 0x0000000140717D90
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::MemoryDetails>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::MemoryDetails& value, uint8* target);   // 0x0000000140717ED0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::AccessibilitySettings& value, uint8* target);   // 0x0000000140717FA0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AudioSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::AudioSettings& value, uint8* target);   // 0x00000001407180C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::AutoMapSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::AutoMapSettings& value, uint8* target);   // 0x0000000140718140
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GameplaySettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GameplaySettings& value, uint8* target);   // 0x00000001407181C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GraphicsSettings& value, uint8* target);   // 0x0000000140718340
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::UISettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::UISettings& value, uint8* target);   // 0x00000001407184C0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::GlobalGameCreationSettings& value, uint8* target);   // 0x00000001407182D0
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray< ::Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings>(int field_number_arg, const ::Blizzard::Telemetry::Fenway::Client::OnlineGameCreationSettings& value, uint8* target);   // 0x00000001407183C0

}  // namespace internal
}  // namespace protobuf
}  // namespace google

// client_game_opened.pb.cc, inlined here by link-time code generation
__forceinline ::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameClientOpened_OpeningContext::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext)
  // optional uint64 opened_at_timestamp = 1;
  if (has_opened_at_timestamp()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt64ToArray(1, this->opened_at_timestamp(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext)
  return target;
}

// 0x000000014071BD20
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::GameClientOpened::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.GameClientOpened)
  // optional .Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext opening_context = 1;
  if (has_opening_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        1, this->opening_context(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 2;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        2, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 3;
  if (has_cpu_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->cpu_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 4;
  if (has_gpu_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->gpu_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 5;
  if (has_memory_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->memory_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AccessibilitySettings accessibility_settings = 6;
  if (has_accessibility_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->accessibility_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AudioSettings audio_settings = 7;
  if (has_audio_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        7, this->audio_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AutoMapSettings automap_settings = 8;
  if (has_automap_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        8, this->automap_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameplaySettings gameplay_settings = 9;
  if (has_gameplay_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        9, this->gameplay_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GlobalGameCreationSettings global_game_creation_settings = 10;
  if (has_global_game_creation_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        10, this->global_game_creation_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 11;
  if (has_graphics_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        11, this->graphics_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings online_game_creation_settings = 12;
  if (has_online_game_creation_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        12, this->online_game_creation_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UISettings ui_settings = 13;
  if (has_ui_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        13, this->ui_settings(), target);
  }

  // optional uint32 total_offline_characters = 14;
  if (has_total_offline_characters()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(14, this->total_offline_characters(), target);
  }

  // optional uint32 total_online_characters = 15;
  if (has_total_online_characters()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32ToArray(15, this->total_online_characters(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.GameClientOpened)
  return target;
}
