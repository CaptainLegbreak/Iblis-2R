// Blizzard::Telemetry::Fenway::Client::UserReportV4::mutable_game_context, as protoc wrote it in user_report_V4.pb.h
#define IBLIS_KEPT_UserReportV4_game_context
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140C06D70
::Blizzard::Telemetry::Fenway::Client::GameContext* Blizzard::Telemetry::Fenway::Client::UserReportV4::mutable_game_context() {
  set_has_game_context();
  if (game_context_ == NULL) game_context_ = new ::Blizzard::Telemetry::Fenway::Client::GameContext;
  // @@protoc_insertion_point(field_mutable:Blizzard.Telemetry.Fenway.Client.UserReportV4.game_context)
  return game_context_;
}
