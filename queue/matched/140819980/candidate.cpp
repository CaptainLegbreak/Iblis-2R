// Blizzard::Telemetry::MessageOptions::~MessageOptions, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::MessageOptions::SharedDtor() {
  if (attribution_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete attribution_;
  }
  if (crm_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete crm_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::MessageOptions::~MessageOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.MessageOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::MessageOptions::MessageOptions() {}

// 0x0000000140819980 thunk vdtor:Blizzard::Telemetry::MessageOptions
