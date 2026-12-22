// Blizzard::Telemetry::Fenway::Client::UserReportV4::SerializeWithCachedSizesToArray, as protoc wrote it in user_report_V4.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_MSG_SIZE __forceinline
#define IBLIS_MSG_TOARRAY __forceinline
#define IBLIS_MSG_READ __forceinline
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_ltcg.h"
#include "user_report_V4.ltcg.h"

// 0x0000000140D77380
::google::protobuf::uint8* Blizzard::Telemetry::Fenway::Client::UserReportV4::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // @@protoc_insertion_point(serialize_to_array_start:Blizzard.Telemetry.Fenway.Client.UserReportV4)
  // optional string category = 1;
  if (has_category()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        1, this->category(), target);
  }

  // optional string description = 2;
  if (has_description()) {
    target =
      ::google::protobuf::internal::WireFormatLite::WriteStringToArray(
        2, this->description(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 3;
  if (has_user_data()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        3, this->user_data(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 4;
  if (has_character_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        4, this->character_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 5;
  if (has_game_context()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        5, this->game_context(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 6;
  if (has_skill_state()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        6, this->skill_state(), target);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 7;
  for (int i = 0; i < this->stats_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        7, this->stats(i), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 8;
  if (has_cpu_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        8, this->cpu_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 9;
  if (has_gpu_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        9, this->gpu_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 10;
  if (has_memory_details()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        10, this->memory_details(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AccessibilitySettings accessibility_settings = 11;
  if (has_accessibility_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        11, this->accessibility_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AudioSettings audio_settings = 12;
  if (has_audio_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        12, this->audio_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AutoMapSettings automap_settings = 13;
  if (has_automap_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        13, this->automap_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameplaySettings gameplay_settings = 14;
  if (has_gameplay_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        14, this->gameplay_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 15;
  if (has_graphics_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        15, this->graphics_settings(), target);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UISettings ui_settings = 16;
  if (has_ui_settings()) {
    target = ::google::protobuf::internal::WireFormatLite::
      WriteMessageNoVirtualToArray(
        16, this->ui_settings(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  // @@protoc_insertion_point(serialize_to_array_end:Blizzard.Telemetry.Fenway.Client.UserReportV4)
  return target;
}
