// Blizzard::Telemetry::Fenway::Client::UserReportV4::mutable_audio_settings, as protoc wrote it in user_report_V4.pb.h
#define IBLIS_KEPT_UserReportV4_audio_settings
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140C82A50
::Blizzard::Telemetry::Fenway::Client::AudioSettings* Blizzard::Telemetry::Fenway::Client::UserReportV4::mutable_audio_settings() {
  set_has_audio_settings();
  if (audio_settings_ == NULL) audio_settings_ = new ::Blizzard::Telemetry::Fenway::Client::AudioSettings;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.UserReportV4.audio_settings)
  return audio_settings_;
}
