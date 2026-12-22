// Blizzard::Telemetry::Fenway::Client::CpuDetails::~CpuDetails, as protoc wrote it in settings_system_cpu.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "settings_system_cpu.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::CpuDetails::SharedDtor() {
  if (vendor_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete vendor_;
  }
  if (brand_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete brand_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::CpuDetails::~CpuDetails() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.CpuDetails)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::CpuDetails::CpuDetails() {}

// 0x000000014074FD50 thunk vdtor:Blizzard::Telemetry::Fenway::Client::CpuDetails
