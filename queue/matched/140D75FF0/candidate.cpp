// Blizzard::Telemetry::Fenway::Client::UserReportV4::~UserReportV4, as protoc wrote it in user_report_V4.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "user_report_V4.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::UserReportV4::SharedDtor() {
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

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::UserReportV4::~UserReportV4() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.UserReportV4)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::UserReportV4::UserReportV4() {}

// 0x0000000140D75FF0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::UserReportV4
