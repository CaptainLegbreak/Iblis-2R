// Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_audio_settings, as protoc wrote it in client_game_closed.pb.h
#define IBLIS_KEPT_GameClientClosed_audio_settings
#include "client_game_closed.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x00000001407137D0
::Blizzard::Telemetry::Fenway::Client::AudioSettings* Blizzard::Telemetry::Fenway::Client::GameClientClosed::mutable_audio_settings() {
  set_has_audio_settings();
  if (audio_settings_ == NULL) audio_settings_ = new ::Blizzard::Telemetry::Fenway::Client::AudioSettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.GameClientClosed.audio_settings)
  return audio_settings_;
}
