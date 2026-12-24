// Blizzard::Telemetry::Fenway::Client::UserReportV4::SharedDtor, as protoc wrote it in user_report_V4.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x0000000140CF1DA0
void Blizzard::Telemetry::Fenway::Client::UserReportV4::SharedDtor() {
  if (category_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete category_;
  }
  if (description_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete description_;
  }
  if (this != default_instance_) {
    delete user_data_;
    delete character_details_;
    delete game_context_;
    delete skill_state_;
    delete cpu_details_;
    delete gpu_details_;
    delete memory_details_;
    delete accessibility_settings_;
    delete audio_settings_;
    delete automap_settings_;
    delete gameplay_settings_;
    delete graphics_settings_;
    delete ui_settings_;
  }
}
