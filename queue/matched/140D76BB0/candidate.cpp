// Blizzard::Telemetry::Fenway::Client::UserReportV4::SerializeWithCachedSizes, as protoc wrote it in user_report_V4.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140D76BB0
void Blizzard::Telemetry::Fenway::Client::UserReportV4::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.UserReportV4)
  // optional string category = 1;
  if (has_category()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      1, this->category(), output);
  }

  // optional string description = 2;
  if (has_description()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->description(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 3;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->user_data(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CharacterDetails character_details = 4;
  if (has_character_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->character_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameContext game_context = 5;
  if (has_game_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->game_context(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.SkillState skill_state = 6;
  if (has_skill_state()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->skill_state(), output);
  }

  // repeated .Blizzard.Telemetry.Fenway.Client.StatEntry stats = 7;
  for (int i = 0; i < this->stats_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->stats(i), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 8;
  if (has_cpu_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->cpu_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 9;
  if (has_gpu_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->gpu_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 10;
  if (has_memory_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->memory_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AccessibilitySettings accessibility_settings = 11;
  if (has_accessibility_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      11, this->accessibility_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AudioSettings audio_settings = 12;
  if (has_audio_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      12, this->audio_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AutoMapSettings automap_settings = 13;
  if (has_automap_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      13, this->automap_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameplaySettings gameplay_settings = 14;
  if (has_gameplay_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      14, this->gameplay_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 15;
  if (has_graphics_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      15, this->graphics_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UISettings ui_settings = 16;
  if (has_ui_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      16, this->ui_settings(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.UserReportV4)
}
