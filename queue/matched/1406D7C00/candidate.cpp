// Blizzard::Telemetry::Fenway::Client::PlayerReport::~PlayerReport, as protoc wrote it in player_report.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_DTOR __declspec(noinline)
#include "player_report.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::PlayerReport::SharedDtor() {
  if (category_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete category_;
  }
  if (description_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete description_;
  }
  if (this != default_instance_) {
    delete user_data_;
    delete character_details_;
  }
}

// 0x00000001406D7C00
IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::PlayerReport::~PlayerReport() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.PlayerReport)
  SharedDtor();
}
