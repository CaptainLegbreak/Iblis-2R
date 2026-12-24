// Blizzard::Telemetry::FieldOptions::New, as protoc wrote it in telemetry_extensions.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "telemetry_extensions.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static FieldOptions* FieldOptions_default_instance_;   // 0x0000000141DEA140
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHCTOR void Blizzard::Telemetry::FieldOptions::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  mapped_type_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  elastic_analyzer_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  realtime_ = false;
  elastic_path_move_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  crm_field_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::FieldOptions::FieldOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.FieldOptions)
}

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
  if (this != FieldOptions_default_instance_) {
  }
}

IBLIS_DTOR Blizzard::Telemetry::FieldOptions::~FieldOptions() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.FieldOptions)
  SharedDtor();
}

// 0x000000014081B040
Blizzard::Telemetry::FieldOptions* Blizzard::Telemetry::FieldOptions::New() const {
  return new FieldOptions;
}
