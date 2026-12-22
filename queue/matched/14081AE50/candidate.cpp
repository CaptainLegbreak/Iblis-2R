// Blizzard::Telemetry::FieldOptions::~FieldOptions, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void Blizzard::Telemetry::FieldOptions::SharedDtor() {
  if (mapped_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete mapped_type_;
  }
  if (elastic_analyzer_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete elastic_analyzer_;
  }
  if (elastic_path_move_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete elastic_path_move_;
  }
  if (crm_field_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete crm_field_name_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::FieldOptions::~FieldOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.FieldOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::FieldOptions::FieldOptions() {}

// 0x000000014081AE50 thunk vdtor:Blizzard::Telemetry::FieldOptions
