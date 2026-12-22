// Blizzard::Telemetry::Fenway::Client::GameClientOpened::SerializeWithCachedSizes, as protoc wrote it in client_game_opened.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "client_game_opened.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014071B600
void Blizzard::Telemetry::Fenway::Client::GameClientOpened::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // @@protoc_insertion_point(serialize_start:Blizzard.Telemetry.Fenway.Client.GameClientOpened)
  // optional .Blizzard.Telemetry.Fenway.Client.GameClientOpened.OpeningContext opening_context = 1;
  if (has_opening_context()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->opening_context(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UserData user_data = 2;
  if (has_user_data()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->user_data(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.CpuDetails cpu_details = 3;
  if (has_cpu_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->cpu_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GpuDetails gpu_details = 4;
  if (has_gpu_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->gpu_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.MemoryDetails memory_details = 5;
  if (has_memory_details()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->memory_details(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AccessibilitySettings accessibility_settings = 6;
  if (has_accessibility_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->accessibility_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AudioSettings audio_settings = 7;
  if (has_audio_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->audio_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.AutoMapSettings automap_settings = 8;
  if (has_automap_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->automap_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GameplaySettings gameplay_settings = 9;
  if (has_gameplay_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      9, this->gameplay_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GlobalGameCreationSettings global_game_creation_settings = 10;
  if (has_global_game_creation_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->global_game_creation_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.GraphicsSettings graphics_settings = 11;
  if (has_graphics_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      11, this->graphics_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.OnlineGameCreationSettings online_game_creation_settings = 12;
  if (has_online_game_creation_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      12, this->online_game_creation_settings(), output);
  }

  // optional .Blizzard.Telemetry.Fenway.Client.UISettings ui_settings = 13;
  if (has_ui_settings()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      13, this->ui_settings(), output);
  }

  // optional uint32 total_offline_characters = 14;
  if (has_total_offline_characters()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(14, this->total_offline_characters(), output);
  }

  // optional uint32 total_online_characters = 15;
  if (has_total_online_characters()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(15, this->total_online_characters(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
  // @@protoc_insertion_point(serialize_end:Blizzard.Telemetry.Fenway.Client.GameClientOpened)
}
